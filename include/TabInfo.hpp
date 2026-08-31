#pragma once

#include "dll.hpp"

namespace object_collab {
    /// @see alpha::editor_tabs::CreateTabIcon
    using CreateTabIcon = std::function<cocos2d::CCNode*()>;
    /// @see alpha::editor_tabs::ToggleTab
    using ToggleTab = std::function<void(bool, cocos2d::CCNode*)>;
    /// @see alpha::editor_tabs::ReloadTab
    using ReloadTab = std::function<void(int, int, cocos2d::CCNode*)>;

    class OBJC_API_DLL TabInfo {
        struct Impl;

        std::unique_ptr<Impl> m_impl;

        TabInfo(std::unique_ptr<Impl> impl);
    public:
        class OBJC_API_DLL Builder {
            friend class TabInfo;

            std::unique_ptr<Impl> m_impl;

            Builder();
        public:
            ~Builder();
            /// @note REQUIRED!
            /// @warning Must be unique and suffixed with _spr.
            [[nodiscard]] Builder&& id(std::string tabID) &&;
            /// @note When this field is not filled, the mod ico will be used as default.
            /// @see alpha::editor_tabs::CreateTabIcon
            [[nodiscard]] Builder&& createTabIcon(CreateTabIcon createTabIcon) &&;
            /// @see alpha::editor_tabs::ToggleTab
            [[nodiscard]] Builder&& toggleTab(ToggleTab toggleTab) &&;
            /// @see alpha::editor_tabs::ReloadTab
            [[nodiscard]] Builder&& reloadTab(ReloadTab reloadTab) &&;
            [[nodiscard]] TabInfo build() &&;
        };

        [[nodiscard]] static Builder builder();

        TabInfo& operator=(TabInfo&& other) noexcept;
        TabInfo& operator=(const TabInfo& other) noexcept = delete;

        TabInfo(TabInfo&& other) noexcept;
        TabInfo(const TabInfo& other) noexcept = delete;
        ~TabInfo();
        [[nodiscard]] geode::ZStringView getID() const;
        [[nodiscard]] bool hasCreateTabIcon() const;
        [[nodiscard]] cocos2d::CCNode* createTabIcon() const;
        [[nodiscard]] const CreateTabIcon& getCreateTabIcon() const;
        [[nodiscard]] bool hasToggleTab() const;
        void toggleTab(bool state, cocos2d::CCNode* tab) const;
        [[nodiscard]] const ToggleTab& getToggleTab() const;
        [[nodiscard]] bool hasReloadTab() const;
        void reloadTab(int rows, int cols, cocos2d::CCNode* tab) const;
        [[nodiscard]] const ReloadTab& getReloadTab() const;
    };
}