---
title: Extra Sprites
order: 5
---

# Extra Sprites

Object-Collab just like Geometry Dash supports adding additional sprites to your objects. This can be done by the following methods:

| Method                   | Description                                                                                                                          | Recommended Layer |
|--------------------------|--------------------------------------------------------------------------------------------------------------------------------------|-------------------|
| `setDetailSprite`        | Sets the detail sprite of the object. Using the detail color channel.                                                                | N.A.              |
| `setGlowSprite`          | Sets the glow sprite of the object. Using the glow color channel.                                                                    | N.A.              |
| `addCustomChild`         | Adds a custom child on the main color channel.                                                                                       | N.A.              |
| `createBackFrame`        | Creates a background object which copies all properties, ensuring that triggers will treat it the same and adds it to the PlayLayer. | `PlayLayer`       |
| `setTriggerTextProperty` | Sets the text shown on triggers based on the value of a property. This will be automatically updated as the property changes.        | `EditorLayer`     |
| `setTriggerText`         | Sets the raw text shown on triggers.                                                                                                 | `EditorLayer`     |

## Overwriting The Original Sprite

CCSprite allows to be reinitialized at any time, easily overwriting the sprite. However to simplify the process a `setSprite` method is provided by Object-Collab.