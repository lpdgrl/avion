#ifndef AVION_CORE_MODEL_MANAGER_H
#define AVION_CORE_MODEL_MANAGER_H 1

  #include <memory>
  #include <functional>
  #include <unordered_map>
  #include <string>
  #include <string_view>
  #include <optional>
  #include <queue>
  #include <type_traits>

  #include "AvionEngineCore/core/Assimp/AssimpModelLoader.hpp"
  #include "AvionEngineCore/core/resource_manager.hpp"
  #include "AvionEngineCore/renderer/model.hpp"
  #include "AvionEngineCore/core/ModelManager/Detail/Utils.hpp"
  #include "AvionEngineCore/core/TextureManager/TextureHandler.hpp"
  #include "AvionEngineCore/core/ModelManager/PrimitiveModel.hpp"

  #include "AvionEngineCore/core/Common/MiCounter.hpp"

  #include "AvionEngineCore/macro.h"

  namespace avion::core::modelmanager
  {
    class ModelManager
    {
      private:
        struct StringHash : public std::hash<std::string_view>
        {
          using is_transparent = void;
        };

      public:
        // NEW API
        using ModelId         = std::uint64_t;
        using ModelMap        = std::unordered_map<ModelId, gfx::Model>;
        using NameModelIdMap  = std::unordered_map<std::string, ModelId, StringHash, std::equal_to<>>;

        template <typename Self>
        using ModelReference  = std::reference_wrapper<std::conditional_t<
          std::is_const_v<std::remove_reference_t<Self>>,
          const gfx::Model,
          gfx::Model>>;

        struct ModelItem;

        using FileName                = std::string;
        using Model                   = gfx::Model;
        using ModelPtr                = std::shared_ptr<Model>;
        using FsPath                  = resman::ResourceManager::FsPath;
        using AssimpModelLoader       = assimp::AssimpModelLoader;
        using CpuModelData            = detail::CpuModelData;
        using ModelHandler            = detail::ModelHandler;
        using Material                = core::material::Material;
        using MaterialType            = core::material::MaterialType;
        using TextureHandler          = texturemanager::detail::TextureHandler;
        using TextureType             = texturemanager::detail::TextureType;
        using PrimitiveType           = detail::PrimitiveType;
        using GpuBufferHandle         = std::uint32_t;

        using Cache                   = std::unordered_map<FileName, ModelItem&>;
        using Storage                 = std::deque<ModelItem>; 

        using ResmanCallback          = std::function<std::optional<FsPath*>(std::string_view filename_model)>;  
        using TextureManagerCallback  = std::function<std::optional<TextureHandler>(const FsPath& path)>;
        using BackendCallback         = std::function<ModelHandler(CpuModelData& model_data)>;
        
        using LoadModelResult         = std::optional<ModelItem>;

        struct ModelItem
        {
          ModelPtr model;
          FileName name;
          std::uint32_t id{};
          GpuBufferHandle gpu_buffer_handle{};
        };

        ModelManager() = default;

        ModelManager(const ModelManager& other) = delete;
        ModelManager(ModelManager&& other) = delete;
        
        ModelManager& operator=(const ModelManager& rhs) = delete;
        ModelManager& operator=(ModelManager&& rhs) = delete;

        ~ModelManager() = default;

        // BEGIN NEW API !!!!
        AV_ATTR_NODISCARD auto Load(std::string_view name) -> std::optional<CpuModelData>;

        AV_ATTR_NODISCARD auto CreateModel(std::string_view filename, CpuModelData& cpu_model_data, Material& material)
          -> ModelId;

        AV_ATTR_NODISCARD auto GetModelID(std::string_view name) const noexcept -> std::optional<ModelId>;

        template <typename Self>
        AV_ATTR_NODISCARD auto GetModel(this Self& self, auto param) noexcept 
          -> std::optional<ModelReference<Self>>;

        template <typename Self>
        AV_ATTR_NODISCARD auto GetModel(this Self& self, std::uint64_t model_id) noexcept 
          -> std::optional<ModelReference<Self>>;

        template <typename Self>
        AV_ATTR_NODISCARD auto GetModel(this Self& self, std::string_view name) noexcept 
          -> std::optional<ModelReference<Self>>;

        AV_ATTR_NODISCARD auto Contains(std::string_view name) const noexcept -> bool;
        // END NEW API !!!!

        LoadModelResult Load(const std::string& filename);
        LoadModelResult Load(PrimitiveType type) noexcept;
        
        // TODO: It's TMP! Create sprite over model manager!!
        LoadModelResult Load(const std::string& filename_sprite, PrimitiveType type) noexcept;

        bool Remove(const std::string& filename) noexcept;

        template <typename Self>
        decltype(auto) Get(this Self& self, const std::string& filename) noexcept;

        std::optional<ModelHandler> GetModelHandle(const std::string& filename) noexcept;
        
        bool Contains(const std::string& filename) const noexcept;

        void SetResmanCallback(ResmanCallback callback);
        void SetBackendCallback(BackendCallback callback);
        void SetTextureManagerCallback(TextureManagerCallback callback) { m_cb_texture = callback; }
        
      protected:

      private:
        template <typename Self>
        decltype(auto) Find(this Self& self, const std::string& filename) noexcept;

        LoadModelResult CreateModelCopy(const std::string& filename) noexcept;

      private:
        common::MiCounter<ModelId>  m_mi_counter;
        ModelMap                    m_models;
        NameModelIdMap              m_models_names;
        
        ResmanCallback              m_cb_resman;
        BackendCallback             m_cb_backend;
        TextureManagerCallback      m_cb_texture;
        Storage                     m_storage;
        Cache                       m_cache;
        std::uint32_t               m_number_copy_models{};
    };

    template <typename Self>
    auto ModelManager::GetModel(this Self& self, auto param) noexcept 
      -> std::optional<ModelReference<Self>>
    {
      using type_param = decltype(param);

      std::optional<ModelReference<Self>> result;
      if constexpr (std::is_same_v<std::string_view, type_param>)
      {
        result = std::move(self.GetModel(std::forward<type_param>(param)));
      }
      else if constexpr (std::is_same_v<std::uint64_t, type_param>)
      {
        result = std::move(self.GetModel(std::forward<type_param>(param)));
      }
      return result;
    }

    template <typename Self>
    auto ModelManager::GetModel(this Self& self, std::string_view name) noexcept 
      -> std::optional<ModelReference<Self>>
    {
      std::optional<ModelReference<Self>> result;
      if (self.m_models_names.contains(name))
      {
        auto model_id = self.m_models_names.at(name);
        return self.GetModel(model_id);
      }
      return result;
    }

    template <typename Self>
    auto ModelManager::GetModel(this Self& self, std::uint64_t model_id) noexcept 
      -> std::optional<ModelReference<Self>>
    {
      std::optional<ModelReference<Self>> result;
      if (self.m_models.contains(model_id))
      {
        result = self.m_models.at(model_id);
        return result;
      }
      return result;
    }

    template <typename Self>
    decltype(auto) ModelManager::Get(this Self& self, const std::string& filename) noexcept
    {
       return self.Find(filename);
    }

    template <typename Self>
    decltype(auto) ModelManager::Find(this Self& self, const std::string& filename) noexcept
    {
      using ReturnType = std::conditional_t<
        std::is_const_v<std::remove_reference_t<Self>>,
        const Model*,
        Model*
      >;
      
      if (auto it_model = self.m_cache.find(filename); it_model != self.m_cache.end())
      {
        return static_cast<ReturnType>(it_model->second.model.get());
      }
      return ReturnType{nullptr};
    }
  } // namespace avion::core::modelmanager

#endif