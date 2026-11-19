#include <utility>

#include "AvionEngineCore/api/opengl/opengl_renderer.hpp"

#include "AvionEngineCore/core/RenderSubsystem/FrameData/GeometryData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/MaterialData.hpp"
#include "AvionEngineCore/core/RenderSubsystem/FrameData/LightData.hpp"

namespace avion::api::backend::opengl
{

  OpenglRenderer::OpenglRenderer(ShaderStorage& shader_storage)
  : m_shader_storage(shader_storage)
  {
  }

  void OpenglRenderer::Init(RenderState state, const std::string& font)
  {
    m_depth_state     = state.depth_state;
    m_stencil_state   = state.stencil_state;
    m_color_state     = state.color_state;
    m_viewport_state  = state.viewport_state;
    m_blend_state     = state.blend_state;

    ApplyDepthState();
    ApplyStencilState();
    ApplyBlendingState();

    // Initialization text (freetype) for render and create opengl buffer for her
    m_text_handle.gl_text.Initialaztion(font);
    auto [it, _] = m_buffer_storage.emplace(++m_last_buffer_id, std::move(OpenglBuffer()));
    auto& buffer = it->second;
    buffer.SetupTextBuffer();
    m_text_handle.buffer_id = m_last_buffer_id;
  }

  // Change current opengl state
  void OpenglRenderer::ApplyCurrentState(const RenderState& render_state) noexcept
  {
    if (render_state.depth_state != m_depth_state)
    {
      m_depth_state = render_state.depth_state;
      ApplyDepthState();
    }

    if (render_state.stencil_state != m_stencil_state)
    {
      m_stencil_state = render_state.stencil_state;
      ApplyStencilState();
    }

    if (render_state.blend_state != m_blend_state)
    {
      m_blend_state = render_state.blend_state;
      ApplyBlendingState();
    }

    if (render_state.color_state != m_color_state)
    {
      m_color_state = render_state.color_state;
    }

    if (render_state.viewport_state != m_viewport_state)
    {
      m_viewport_state = render_state.viewport_state;
      ApplyViewportState();
    }
  }

  void OpenglRenderer::PrepareDraw() const noexcept
  {
    auto [red, blue, green, alpha] = m_color_state;
    glClearColor(red, blue, green, alpha);
    // TODO: Clear buffers only when he enabled
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
  }

  auto OpenglRenderer::SetViewMatrix(const glm::mat4& view_matrix) -> void
  {
    std::string shader_name("model");
    m_shader_storage.PutData(shader_name, "view", view_matrix);
  }

  auto OpenglRenderer::SetCameraPosition(const glm::vec3& camera_position) -> void
  {
    std::string shader_name("model");
    m_shader_storage.PutData(shader_name, "view_pos", camera_position);
  }

  auto OpenglRenderer::SetLightData(const LightData& data) -> void
  {
    std::string shader_name("model");
  }

  auto OpenglRenderer::SetMaterial(const MaterialData& data, const std::uint8_t render_option) -> void
  {
    std::string shader_name("model");
    m_shader_storage.PutData(shader_name, "material.fl_shininess", data.shininess);

    m_shader_storage.PutData(shader_name, "material_type.is_texture", 
      render_option & std::to_underlying(RenderOption::kSolidColorMaterial) ? false : true
    );

    if (render_option & std::to_underlying(RenderOption::kSolidColorMaterial)) 
    {
      m_shader_storage.PutData(shader_name, "solid_color", data.color);
    }

    if (render_option & std::to_underlying(RenderOption::kTextureMaterial))
    { 
      int num_tex_unit = 0;
      if (!data.diffuse_material.empty())
      {
        BindTexture2D(shader_name, data.diffuse_material, num_tex_unit);
      }
      
      if (!data.specular_material.empty())
      {
        BindTexture2D(shader_name, data.specular_material, num_tex_unit);
      }
    }
  }

  auto OpenglRenderer::SetTransform(const Transform& transform) -> void
  {
    std::string shader_name("model");
    m_shader_storage.PutData(shader_name, "model", transform.GetMatrix());
  }

  auto OpenglRenderer::DrawGeometry(const GeometryData& data) -> void
  {
    std::string shader_name("model");
    m_shader_storage.UseShader(shader_name);

    auto it = m_buffer_storage.find(data.gpu_resource);
    assert(!(it == m_buffer_storage.end()) && "OpenglRenderer::Draw(RenderItem item): buffer id isn't exists");

    const auto& buffer = it->second;
    glBindVertexArray(buffer.GetIdVao());

    for (auto& mesh : data.mesh_range)
    {
      glDrawElements(GL_TRIANGLES, mesh.index_count, GL_UNSIGNED_INT, 
        std::bit_cast<void*>(mesh.first_index * sizeof(std::uint32_t))
      );
    }
    glBindVertexArray(0);
  }

  std::tuple<std::size_t, std::size_t, std::size_t> OpenglRenderer::Draw(const RenderItem &item) const noexcept
  {
    m_shader_storage.UpdateStateShadersReloaded("projection", m_projection);
    
    using RenderOption = api::backend::detail::RenderOption;
    using LightType    = api::backend::detail::LightSrcRenderableType;

    std::string shader("model");
    auto&& buffer_id      = item.model_handler.id;
    auto&& transform      = item.transform;
    auto&& mesh_range     = item.mesh_range;
    auto&& diffuse_range  = item.diffuse_range;
    auto&& specular_range = item.specular_range;
    auto&& view_matrix    = item.view_matrix;
    auto&& view_position  = item.view_position;
    auto&& model_matrix   = transform.GetMatrix();
    auto&& solid_color    = item.solid_color;
    auto&& render_option  = item.render_item_option;
    auto&& light_src      = item.light_src_renderable;
    auto&& render_state   = item.render_state;
    auto&& has_animation  = item.has_animation;
    auto&& final_bones_matrices = item.final_bones_matrices;
    auto&& is_material_override = item.is_material_override;
    auto&& material_diffuse_override = item.material_diffuse_override;
    auto&& material_specular_override = item.material_specular_override;

    m_shader_storage.PutData(shader, "material.fl_shininess", light_src.shininess);

    m_shader_storage.PutData(shader, "material_type.is_texture", 
      render_option & static_cast<std::uint8_t>(RenderOption::kSolidColorMaterial) ? false : true
    );

    if (render_option & static_cast<std::uint8_t>(RenderOption::kSolidColorMaterial)) 
    {
      m_shader_storage.PutData(shader, "solid_color", solid_color);
    }

    if (render_option & static_cast<std::uint8_t>(RenderOption::kLightRenderable))
    {
      switch(light_src.light_src_type)
      {
        case LightType::kDirLightSrc:
        {
          m_shader_storage.PutData(shader, "light_type.is_dir_light", true);
          m_shader_storage.PutData(shader, "dir_light.direction", light_src.position);
          m_shader_storage.PutData(shader, "dir_light.ambient", light_src.ambient);
          m_shader_storage.PutData(shader, "dir_light.diffuse", light_src.diffuse);
          m_shader_storage.PutData(shader, "dir_light.specular", light_src.specular);
          break;
        }
        case LightType::kPointLightSrc:
        {
          for (int i = 0; i < light_src.number_point_light; ++i)
          {
            m_shader_storage.PutData(shader, "light_type.is_point_light", true);
            m_shader_storage.PutData(shader, "number_point_lights", light_src.number_point_light);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].position", light_src.position);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].ambient", light_src.ambient);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].diffuse", light_src.diffuse);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].specular", light_src.specular);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].constant", light_src.constant);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].linear", light_src.linear);
            m_shader_storage.PutData(shader, "point_light["+ std::to_string(i) + "].quadratic", light_src.quadratic);
          }
          break;
        }
        case LightType::kSpotLightSrc:
        { 
          for (int i = 0; i < light_src.number_spot_light; ++i)
          {
            m_shader_storage.PutData(shader, "light_type.is_spot_light", true);
            m_shader_storage.PutData(shader, "number_spot_lights", light_src.number_spot_light);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].position", light_src.position);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].direction", light_src.direction);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].ambient", light_src.ambient);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].diffuse", light_src.diffuse);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].specular", light_src.specular);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].constant", light_src.constant);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].linear", light_src.linear);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].quadratic", light_src.quadratic);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].cut_off", light_src.cutoff);
            m_shader_storage.PutData(shader, "spot_light["+ std::to_string(i) + "].outer_cut_off", light_src.outer_cutoff);
          }
          break;
        }
      }
    }

    m_shader_storage.PutData(shader, "view", view_matrix);
    m_shader_storage.PutData(shader, "view_pos", view_position);
    m_shader_storage.PutData(shader, "model", model_matrix);
    m_shader_storage.PutData(shader, "has_animation", (has_animation ? true : false));

    if (has_animation)
    {
      for (int i = 0; i < final_bones_matrices.size(); ++i)
      {
        m_shader_storage.PutData(shader, "final_bones_matrices[" + std::to_string(i) + "]", final_bones_matrices[i]);
      }
    }
    if (render_option & static_cast<std::uint8_t>(RenderOption::kTextureMaterial))
    { 
      int num_tex_unit = 0;
      if (is_material_override)
      {
        if (material_diffuse_override.id > 0)
        {
          BindTexture2D(material_diffuse_override, num_tex_unit);
        }
        if (material_specular_override.id > 0)
        {
          BindTexture2D(material_specular_override, num_tex_unit);
        }
      }
      else 
      {
        if (!diffuse_range.empty())
        {
          BindTexture2D(shader, diffuse_range, num_tex_unit);
        }
        
        if (!specular_range.empty())
        {
          BindTexture2D(shader, specular_range, num_tex_unit);
        }
      }
    }
    m_shader_storage.UseShader(shader);

    auto it = m_buffer_storage.find(buffer_id);
    assert(!(it == m_buffer_storage.end()) && "OpenglRenderer::Draw(RenderItem item): buffer id isn't exists");

    auto&& buffer = it->second;
    glBindVertexArray(buffer.GetIdVao());

    std::size_t num_vertex{};
    std::size_t num_indice{};
    std::size_t num_draw_calls{};
    for (auto& m : mesh_range)
    {
      glDrawElements(GL_TRIANGLES, m.index_count, GL_UNSIGNED_INT, 
        std::bit_cast<void*>(m.first_index * sizeof(std::uint32_t))
      );
      num_vertex += m.vertex_count;
      num_indice += m.index_count;
      ++num_draw_calls;
    }

    if (render_option & static_cast<std::uint8_t>(RenderOption::kTextureMaterial))
    {
      if (is_material_override)
      {
        UnBindTexture2D(material_diffuse_override);
        UnBindTexture2D(material_diffuse_override);
      }
      else 
      {
        UnBindTexture2D(diffuse_range);
        UnBindTexture2D(specular_range);
      }
    }

    glBindVertexArray(0);

    return std::make_tuple(num_vertex, num_indice, num_draw_calls);
  }

  void OpenglRenderer::DrawItem2D(const RenderItem2D& item) const noexcept
  {
    m_shader_storage.UpdateStateShadersReloaded("projection", m_projection);
    
    std::string shader("block");
    auto&& buffer_id      = item.model_handler.id;
    auto&& mesh_range     = item.mesh_range;
    auto&& diffuse_range  = item.diffuse_range;
    auto&& view_matrix    = item.view_matrix;
    auto&& view_position  = item.view_position;
    auto&& position = item.position;
    auto&& transform = item.transform;
    auto&& ratio_light = item.ratio_light;
    auto&& ratio_scale = item.ratio_scale;
    auto&& is_inside_light_radius = item.is_inside_light_radius;
    auto&& is_flip_x = item.is_flip_x;

    glm::mat4 model_matrix = glm::mat4(1.f);
    float x = position.x * ratio_scale;
    float y = position.y * ratio_scale;
    float z = position.z * ratio_scale;
    
    model_matrix = glm::translate(model_matrix, glm::vec3(x, y, z));
    model_matrix = glm::scale(model_matrix, glm::vec3(ratio_scale, ratio_scale, z));

    glm::vec3 view = glm::vec3(view_position.x, view_position.y, 0);

    // m_shader_storage.PutData(shader, "projection", m_projection);
    // m_shader_storage.PutData(shader, "view_matrix", view_matrix);
    // m_shader_storage.PutData(shader, "view", view);

    m_shader_storage.PutData(shader, "model_matrix", model_matrix);
    m_shader_storage.PutData(shader, "is_inside_light", is_inside_light_radius);
    m_shader_storage.PutData(shader, "ratio_light", ratio_light);
    m_shader_storage.PutData(shader, "flip_x", is_flip_x);

    int num_tex_unit = 0;

    if (!diffuse_range.empty())
    {
      BindTexture2D(shader, diffuse_range, num_tex_unit);
    }

    m_shader_storage.UseShader(shader);

    auto it = m_buffer_storage.find(buffer_id);
    assert(!(it == m_buffer_storage.end()) && "OpenglRenderer::Draw(RenderItem item): buffer id isn't exists");

    auto&& buffer = it->second;
    glBindVertexArray(buffer.GetIdVao());

    for (auto& m : mesh_range)
    {
      glDrawElements(GL_TRIANGLES, m.index_count, GL_UNSIGNED_INT, 
        std::bit_cast<void*>(m.first_index * sizeof(std::uint32_t))
      );
    }
    glBindVertexArray(0);
  }

  void OpenglRenderer::DrawText(const std::string& text, float x, float y, float scale, glm::vec3 color) noexcept
  {
    std::string shader("text");
    m_shader_storage.PutData(shader, "text_color", color);
    m_shader_storage.PutData(shader, "projection", m_projection);
    m_shader_storage.UseShader(shader);

    glActiveTexture(GL_TEXTURE0);
    // TODO: Added Get method for buffer handle
    auto& handle_buffer = m_buffer_storage.find(m_text_handle.buffer_id)->second;
    glBindVertexArray(handle_buffer.GetIdVao());

    // iterate through all characters
    std::string::const_iterator c;
    for (c = text.begin(); c != text.end(); c++) 
    {
      Character ch = m_text_handle.gl_text.GetCharacter(*c);

      float xpos = x + ch.bearing.x * scale;
      float ypos = y - (ch.size.y - ch.bearing.y) * scale;

      float w = ch.size.x * scale;
      float h = ch.size.y * scale;
      // update VBO for each character
      float vertices[6][4] = 
      {
        { xpos,     ypos + h,   0.0f, 0.0f },            
        { xpos,     ypos,       0.0f, 1.0f },
        { xpos + w, ypos,       1.0f, 1.0f },

        { xpos,     ypos + h,   0.0f, 0.0f },
        { xpos + w, ypos,       1.0f, 1.0f },
        { xpos + w, ypos + h,   1.0f, 0.0f }           
      };
      // Renderer glyph texture over quad
      glBindTexture(GL_TEXTURE_2D, ch.texture_id);
      
      // update content of VBO memory
      glBindBuffer(GL_ARRAY_BUFFER, handle_buffer.GetIdVbo());
      glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // be sure to use glBufferSubData and not glBufferData

      // Renderer quad
      glDrawArrays(GL_TRIANGLES, 0, 6);
      // now advance cursors for next glyph (note that advance is number of 1/64 pixels)
      x += (ch.advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
    }
    glBindVertexArray(0);
  }

  auto OpenglRenderer::DrawOutliner2D(const RenderItem2D& item) const noexcept -> void
  {
    m_shader_storage.UpdateStateShadersReloaded("projection", m_projection);
    
    std::string shader("outliner");
    auto&& buffer_id      = item.model_handler.id;
    auto&& mesh_range     = item.mesh_range;
    auto&& position = item.position;
    auto&& transform = item.transform;
    auto&& ratio_scale = item.ratio_scale;
    auto&& utime = item.utime;
    
    glm::mat4 model_matrix = glm::mat4(1.f);
    float x = position.x * ratio_scale;
    float y = position.y * ratio_scale;
    float z = position.z * ratio_scale;
    
    model_matrix = glm::translate(model_matrix, glm::vec3(x, y, z));
    model_matrix = glm::scale(model_matrix, glm::vec3(ratio_scale, ratio_scale, z));

    m_shader_storage.PutData(shader, "model_matrix", model_matrix);
    m_shader_storage.PutData(shader, "utime", utime);

    m_shader_storage.UseShader(shader);

    auto it = m_buffer_storage.find(buffer_id);
    assert(!(it == m_buffer_storage.end()) && "OpenglRenderer::DrawOutliner(const RenderItem2D& item): buffer id isn't exists");

    auto&& buffer = it->second;
    glBindVertexArray(buffer.GetIdVao());

    for (auto& m : mesh_range)
    {
      glDrawElements(GL_TRIANGLES, m.index_count, GL_UNSIGNED_INT, 
        std::bit_cast<void*>(m.first_index * sizeof(std::uint32_t))
      );
    }
    glBindVertexArray(0);
  }

  void OpenglRenderer::BindTexture2D(const std::string& shader, 
    const MaterialRange& range, int& number) const noexcept
  {
    int shader_num_texture = 1;
    for (auto& material : range)
    {
      std::string name_texture("material.");
      switch(material.type)
      {
        case TextureType::kDiffuse:
        {
          name_texture.append("diffuse");
          name_texture.append(std::to_string(shader_num_texture));
          break;
        }
        case TextureType::kSpecular:
        { 
          name_texture.append("specular");
          name_texture.append(std::to_string(shader_num_texture));
          break;
        }
        case TextureType::kEmission:
        {
          name_texture.append("emission");
          name_texture.append(std::to_string(shader_num_texture));
          break;
        }
      }

      glActiveTexture(GL_TEXTURE0 + number);
      m_shader_storage.PutData(shader, name_texture, number++);
      m_texture2d_storage.find(material.id)->second.Bind();
      shader_num_texture++;
    }
  }

  auto OpenglRenderer::BindTexture2D(const TextureHandler handler, int& num_texture) const noexcept -> void
  {
    std::string name_texture("material.");
    switch(handler.type)
    {
      case TextureType::kDiffuse:
      {
        name_texture.append("diffuse1");
        break;
      }
      case TextureType::kSpecular:
      {
        name_texture.append("specular1");
        break;
      }
    }

    glActiveTexture(GL_TEXTURE0 + num_texture);
    m_shader_storage.PutData("model", name_texture, num_texture++);
    m_texture2d_storage.find(handler.id)->second.Bind();
  }

  auto OpenglRenderer::UnBindTexture2D(const TextureHandler handler) const noexcept -> void
  {
    m_texture2d_storage.find(handler.id)->second.UnBind();
  }

  void OpenglRenderer::UnBindTexture2D(const MaterialRange& range) const noexcept
  {
    for (auto& material : range)
    {
      m_texture2d_storage.find(material.id)->second.UnBind();
    }
  }

  OpenglRenderer::BufferId OpenglRenderer::CreateBuffer(MeshData mesh_data)
  {
    auto [it, _] = m_buffer_storage.emplace(++m_last_buffer_id, std::move(OpenglBuffer()));
    auto& buffer = it->second;

    buffer.SetupBuffer(mesh_data);
    return it->first;
  }

  OpenglRenderer::Texture2dId OpenglRenderer::CreateTexture2D(Texture2dData data)
  {
    auto [it, _] = m_texture2d_storage.emplace(++m_last_texture_id, std::move(OpenglTexture2D()));
    auto& texture2d = it->second;

    texture2d.SetupTexture(data);
    return it->first;
  }

  void OpenglRenderer::CreateFrameBuffer(const std::string& name, float width, float height)
  {
    auto [it, result] = m_framebuffer_storage.try_emplace(name, width, height);
    auto& framebuffer = it->second;

    framebuffer.SetupFrameBuffer();
  }

  void OpenglRenderer::ApplyDepthState() const noexcept
  {
    if (!m_depth_state.enabled)
    {
      glDisable(GL_DEPTH_TEST);
      return;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthMask(m_depth_state.depth_mask);
    glDepthFunc(detail::ToOpenGLCompareFunc(m_depth_state.depth_func));
  }

  void OpenglRenderer::ApplyStencilState() const noexcept
  {
    if (!m_stencil_state.enabled)
    {
      glDisable(GL_STENCIL_TEST);
      return;
    }

    auto [_, stencil_func,
      stencil_fail, stencil_depth_fail, stencil_depth_pass,
      stencil_ref, stencil_func_mask, stencil_mask] = m_stencil_state;

    glEnable(GL_STENCIL_TEST);
    glStencilOp(
      detail::ToOpenGLStencilAction(stencil_fail),
      detail::ToOpenGLStencilAction(stencil_depth_fail),
      detail::ToOpenGLStencilAction(stencil_depth_pass)
    );
    glStencilFunc(
      detail::ToOpenGLCompareFunc(stencil_func),
      stencil_ref,
      stencil_func_mask
    );
    glStencilMask(stencil_mask);
  }

  void OpenglRenderer::ApplyBlendingState() const noexcept
  {
    if (!m_blend_state.enabled)
    {
      glDisable(GL_BLEND);
      return;
    }

    auto [_, blend_source_factor, blend_destination_factor, bledn_equation] = m_blend_state;
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }

  void OpenglRenderer::ApplyViewportState() const noexcept
  {
    glViewport(
      m_viewport_state.x_viewport, 
      m_viewport_state.y_viewport, 
      m_viewport_state.width_viewport,
      m_viewport_state.height_viewport
    );
  }

  void OpenglRenderer::ApplyColorState() const noexcept
  {

  }

  void OpenglRenderer::SetOrthoProjection(const OrthoProjection& projection) noexcept
  {
    m_projection = glm::ortho(projection.left,
      projection.right, projection.bottom, projection.top, projection.z_near, projection.z_far);

    SubmitProjectionMatrixToShader();
  }

  void OpenglRenderer::SetPerspectiveProjection(PerspectiveProjection& projection) noexcept
  {
    m_projection = glm::perspective(glm::radians(projection.fov),
      static_cast<float>(projection.width) / static_cast<float>(projection.height), projection.near, projection.far);

    SubmitProjectionMatrixToShader();
  }

  void OpenglRenderer::SubmitProjectionMatrixToShader() const noexcept
  {
    for (const auto& [_, shader] : m_shader_storage.GetStorage())
    {
      shader->PutData("projection", m_projection);
    }
  }

  OpenglFrameBuffer& OpenglRenderer::GetFrameBuffer(const std::string name)
  {
    auto it = m_framebuffer_storage.find(name);
    // assert(it != m_framebuffer_storage.end() && "OpenglRenderer::GetFrameBuffer: framebuffer isn't exists!");
    return it->second;
  }

} // namespace avion::api::backend::opengl

namespace avion::api::backend::opengl::detail
{
  GLenum ToOpenGLCompareFunc(backend::detail::CompareFunc func)
  {
    namespace bkd = backend::detail;

    switch (func)
    {
      case bkd::CompareFunc::Always:
      {
        return GL_ALWAYS;
      }
      case bkd::CompareFunc::Equal:
      {
        return GL_EQUAL;
      }
      case bkd::CompareFunc::Gequal:
      {
        return GL_GEQUAL;
      }
      case bkd::CompareFunc::Greater:
      {
        return GL_GREATER;
      }
      case bkd::CompareFunc::Lequal:
      {
        return GL_LEQUAL;
      }
      case bkd::CompareFunc::Less:
      {
        return GL_LESS;
      }
      case bkd::CompareFunc::Never:
      {
        return GL_NEVER;
      }
      case bkd::CompareFunc::Notequal:
      {
        return GL_NOTEQUAL;
      }
    }
    std::unreachable();
  }

  GLenum ToOpenGLStencilAction(backend::detail::StencilAction action)
  {
    namespace bkd = backend::detail;

    switch (action)
    {
      case bkd::StencilAction::Zero:
      {
        return GL_ZERO;
      }
      case bkd::StencilAction::Replace:
      {
        return GL_REPLACE;
      }
      case bkd::StencilAction::Keep:
      {
        return GL_KEEP;
      }
      case bkd::StencilAction::Invert:
      {
        return GL_INVERT;
      }
      case bkd::StencilAction::IncrementWrap:
      {
        return GL_INCR_WRAP;
      }
      case bkd::StencilAction::Increment:
      {
        return GL_INCR;
      }
      case bkd::StencilAction::DecrementWrap:
      {
        return GL_DECR_WRAP;
      }
      case bkd::StencilAction::Decrement:
      {
        return GL_DECR;
      }
    }
    std::unreachable();
  }

  GLenum ToOpenGLBlendingFunc(backend::detail::BlendingFunc func)
  {
    namespace bkd = backend::detail;

    switch (func)
    {
      case bkd::BlendingFunc::Zero:
      {
        return GL_ZERO;
      }
      case bkd::BlendingFunc::One:
      {
        return GL_ONE;
      }
      case bkd::BlendingFunc::SourceColor:
      {
        return GL_SRC_COLOR;
      }
      case bkd::BlendingFunc::OneMinusSourceColor:
      {
        return GL_ONE_MINUS_SRC_COLOR;
      }
      case bkd::BlendingFunc::DestinationColor:
      {
        return GL_DST_COLOR;
      }
      case bkd::BlendingFunc::OneMinusDestinationColor:
      {
        return GL_ONE_MINUS_DST_COLOR;
      }
      case bkd::BlendingFunc::SourceAlpha:
      {
        return GL_SRC_ALPHA;
      }
      case bkd::BlendingFunc::OneMinusSourceAlpha:
      {
        return GL_ONE_MINUS_SRC_ALPHA;
      }
      case bkd::BlendingFunc::DestinationAlpha:
      {
        return GL_DST_ALPHA;
      }
      case bkd::BlendingFunc::OneMinusDestinationAlpha:
      {
        return GL_ONE_MINUS_DST_ALPHA;
      }
      case bkd::BlendingFunc::ConstantColor:
      {
        return GL_CONSTANT_COLOR;
      }
      case bkd::BlendingFunc::OneMinusConstantColor:
      {
        return GL_ONE_MINUS_CONSTANT_COLOR;
      }
      case bkd::BlendingFunc::ConstantAlpha:
      {
        return GL_CONSTANT_ALPHA;
      }
      case bkd::BlendingFunc::OneMinusConstantAlpha:
      {
        return GL_ONE_MINUS_CONSTANT_ALPHA;
      }
    }
    std::unreachable();
  }

  GLenum ToOpenGLBlendEquation(backend::detail::BlendEquation equation)
  {
    namespace bkd = backend::detail;
    switch(equation)
    {
      case bkd::BlendEquation::Add:
      {
        return GL_FUNC_ADD;
      }
      case bkd::BlendEquation::Subtract:
      {
        return GL_FUNC_SUBTRACT;
      }
      case bkd::BlendEquation::ReverseSubtract:
      {
        return GL_FUNC_REVERSE_SUBTRACT;
      }
      case bkd::BlendEquation::Min:
      {
        return GL_MIN;
      }
      case bkd::BlendEquation::Max:
      {
        return GL_MAX;
      }
    }
    std::unreachable();
  }
} // namespace avion::api::backend::opengl
