#ifndef AVION_CORE_MODEL_MANAGER_H
#define AVION_CORE_MODEL_MANAGER_H 1

  #include <unordered_map>
  #include <string>
  #include <string_view>
  #include <optional>
  #include <type_traits>

  #include "AvionEngineCore/renderer/model.hpp"
  #include "AvionEngineCore/core/ModelManager/Detail/Utils.hpp"
  #include "AvionEngineCore/core/Common/MiCounter.hpp"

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
        using Model           = gfx::Model;
        using ModelId         = std::uint64_t;
        using ModelMap        = std::unordered_map<ModelId, Model>;
        using NameModelIdMap  = std::unordered_map<std::string, ModelId, StringHash, std::equal_to<>>;

        using Material        = core::material::Material;
        using CpuModelData    = detail::CpuModelData;
        
        template <typename Self>
        using ModelReference  = std::reference_wrapper<std::conditional_t<
          std::is_const_v<std::remove_reference_t<Self>>,
          const gfx::Model,
          gfx::Model>>;


        ModelManager() = default;

        ModelManager(const ModelManager& other) = delete;
        ModelManager(ModelManager&& other) = delete;
        
        ModelManager& operator=(const ModelManager& rhs) = delete;
        ModelManager& operator=(ModelManager&& rhs) = delete;

        ~ModelManager() = default;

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
        
      private:
        common::MiCounter<ModelId>  m_mi_counter;
        ModelMap                    m_models;
        NameModelIdMap              m_models_names;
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
  } // namespace avion::core::modelmanager

#endif