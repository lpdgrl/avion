#ifndef AVION_API_IRENDERER_H
#define AVION_API_IRENDERER_H 1

  #include <string>
  #include <cstdint>

  #include "AvionEngineCore/api/backend/renderstate.hpp"
  #include "AvionEngineCore/api/backend/RenderItem.hpp"
  #include "AvionEngineCore/api/backend/RenderItem2D.hpp"

  namespace avion::core::rendersubsystem::detail
  {
    struct LightData;
    struct GeometryData;
    struct MaterialData;
    struct AnimationData;
  }

  namespace avion::api::backend
  {
    class IRenderer
    {
      public: 
        using RenderState = backend::detail::RenderState;
        using RenderItem  = backend::detail::RenderItem;
        using RenderItem2D = backend::detail::RenderItem2D;
        using OrthoProjection = backend::detail::OrthoProjection;
        using PerspectiveProjection = backend::detail::PerspectiveProjection;
        using MeshData = backend::detail::MeshData;
        using Texture2dData = backend::detail::Texture2dData;
        using Texture2dId = std::uint32_t;

        using Transform = gfx::Transform;
        using LightData = core::rendersubsystem::detail::LightData;
        using GeometryData = core::rendersubsystem::detail::GeometryData;
        using MaterialData = core::rendersubsystem::detail::MaterialData;
        using AnimationData = core::rendersubsystem::detail::AnimationData;
        using RenderOption = backend::detail::RenderOption;

        IRenderer()  = default;
        virtual ~IRenderer() = default;

        virtual void Init(RenderState state, const std::string& font) = 0;
        virtual void ApplyCurrentState(const RenderState& render_state) noexcept = 0;
        virtual void PrepareDraw() const noexcept = 0;

        virtual void DrawItem2D(const RenderItem2D& item) const noexcept = 0;
        virtual void DrawText(const std::string& text, float x, float y, float scale, glm::vec3 color) noexcept = 0;

        virtual void SetOrthoProjection(const OrthoProjection& projection) noexcept = 0;
        virtual void SetPerspectiveProjection(PerspectiveProjection& projection) noexcept = 0;

        // Interface for interact with graphics objects
        virtual std::uint32_t CreateBuffer(MeshData mesh_data) = 0;
        virtual Texture2dId CreateTexture2D(Texture2dData data) = 0;
        virtual void CreateFrameBuffer(const std::string& name, float width, float height) = 0;

        // NEW API!!!!
        virtual auto SetViewMatrix(const glm::mat4& view_matrix) -> void = 0;
        virtual auto SetCameraPosition(const glm::vec3& camera_position) -> void = 0;
        virtual auto SetLightData(const LightData& data) -> void = 0;
        virtual auto SetMaterial(const MaterialData& data, const std::uint8_t render_option) -> void = 0;
        virtual auto SetTransform(const Transform& transform) -> void = 0;
        virtual auto SetAnimation(const AnimationData& data) -> void = 0;
        virtual auto DrawGeometry(const GeometryData& data) -> void = 0;
        

      private:
    };
      
  } // namespace avion::api::backend

#endif