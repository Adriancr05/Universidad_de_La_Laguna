# Autonomous Systems

| **Year**       | 3rd · Winter semester · 2025/2026 · Erasmus+ at UHK |
| -------------- | --------------------------------------------------- |
| **Credits**    | 5 ECTS · KIT/AAUTS                                  |
| **Department** | Department of Information Technologies (KIT)        |

Course taken during my Erasmus+ exchange at the **University of Hradec Králové** (Czech Republic), taught entirely in English. It introduces **intelligent agents** and **multi-agent systems** (MAS) and the methods used to conceptualise them. The system is not programmed: it is analysed and designed in depth with the **Agent Modeling Language (AML)**, so that it could be implemented later. The course is assessed through a pair project, its presentation and a written exam.

## Syllabus

| Lectures | Seminars |
|----------|----------|
| Introduction to agents and multi-agent systems | NetLogo demonstration examples |
| Knowledge representation | Literature research and state of the art |
| Expert systems | Mind mapping |
| Intelligent agents: architectures and interactions | **PEAS** and the **ODD+D** protocol |
| Conceptualisation with UML | Introduction to UML |
| **AML** modelling (parts 1 and 2) | Introduction to AML and StarUML |
| Applications | Working on projects and presentations |

## Project: Autonomous Garden

📁 [`Autonomous Garden/`](Autonomous%20Garden) · 📄 [Project protocol](Autonomous%20Garden/Autonomous%20Garden.pdf) · 📊 [Presentation](Autonomous%20Garden/Autonomous%20Garden%20%28Presentation%29.pdf)

Pair project: the analysis and design of a multi-agent system that **looks after a garden autonomously**, using water, nutrients and energy efficiently. The garden is split into zones with different microclimates, and each zone is managed by specialised agents that perceive the environment through sensors and act on it through actuators.

### Part 1: Analysis

1. **State of the art**: literature review of multi-agent systems in garden and agriculture management, IoT as the perception layer, GIS for spatial decisions, case studies and open research gaps. The review is then compared with the answer of a generative AI tool to the same question.
2. **Mind map** of the domain, made with CmapTools ([`Mind Map.jpg`](Autonomous%20Garden/Mind%20Map.jpg)).
3. **PEAS** description of each agent:

| Agent | Sensors | Actuators |
|-------|---------|-----------|
| Irrigation | Soil moisture probes, rain sensors, thermometers | Electric valves, pumps, sprinklers |
| Nutrient management | pH sensors, electrical conductivity sensors, optical growth sensors | Automated dispensers, micro-dosing pumps |
| Pest control | Infrared motion sensors, cameras, leaf health imaging | Organic pesticide nozzles, ultrasonic deterrents |
| Maintenance | Ultrasonic rangefinders, LiDAR, image sensors | Robotic arms, automated mowers, trimming tools |

4. **ODD+D protocol** (Overview, Design concepts and Details + Decision): purpose of the model, entities, how the agents adapt their decisions to new environmental readings, initial state and possible implementation (NetLogo, AnyLogic or Python libraries).

### Part 2: Design with AML

- **Entity diagram**: the `Garden` environment, the agent types with their attributes and behaviours (`monitor`, `decide`, `activate`, `stop`) and the resources they use (`Water`, `Fertilizer`, `OrganicPesticide`).
- **Society diagram**: the `GardenManagementSystem` organisation unit with four roles (Irrigation, Nutrition, PestControl, Maintenance), each played by one agent, and the social associations between roles. For example, Irrigation and Nutrition share soil data, and PestControl alerts Maintenance when physical intervention is needed.
- **Service diagrams**: the services each agent provides and uses.

The diagrams are drawn in StarUML:
- [`Entity Diagram.mdj`](Autonomous%20Garden/Entity%20Diagram.mdj) opens with current versions of [StarUML](https://staruml.io/).
- [`Diagrams.uml`](Autonomous%20Garden/Diagrams.uml), with the society and service diagrams, uses the **AML profile**, so it needs the legacy StarUML 5 (or [WhiteStarUML](https://sourceforge.net/projects/whitestaruml/)) with the AML add-in that was used in the seminars.

**Technologies:** AML · UML · StarUML · PlantUML · CmapTools
