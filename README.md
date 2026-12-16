<div align="center">

<img src="Assets/Branding/Signature.svg" width="120" alt="DISSONANCE Signature Symbol">

# D I S S O N A N C E · W P E

**ADAPTIVE VOCAL DEREVERBERATION**

### ALPHA 0.2.2 / BLACK EDITION

**Разработка: эти разногласия**

</div>

---

> **ACTIVE DEVELOPMENT / ALPHA SOFTWARE**
>
> Проект активно разрабатывается. Сборки экспериментальные: возможны ошибки, изменения интерфейса и несовместимость будущих версий. Успешная CI-сборка не означает завершённый звуковой QA.

## Скачать — DOWNLOADS

| Сборка | Загрузка |
|:---|:---|
| Windows · Alpha 0.2.2 · CI #8 | [GitHub Actions — Artifacts](https://github.com/h2hreconnected-cmd/dissonance-wpe/actions/runs/48826681703) |

Артефакты CI имеют ограниченный срок хранения. Постоянные релизы будут доступны после публикации в [Releases](https://github.com/h2hreconnected-cmd/dissonance-wpe/releases).

**Связь / Contact:** [эти разногласия — SoundCloud](https://soundcloud.com/hollalottahash)

**DISSONANCE SERIES:** [BLACK EDITION](https://github.com/h2hreconnected-cmd/dissonancevst) · [WPE](https://github.com/h2hreconnected-cmd/dissonance-wpe)



## О проекте

Самостоятельный исследовательский DSP-проект для подавления поздних акустических отражений в вокале. Цель — обработка в реальном времени без нейросети с последующей оценкой возможности интеграции в ROOM CLEAN.

## Научная и инженерная основа

**WPE (Weighted Prediction Error)** — взвешенное линейное предсказание в частотной области. Задержанные спектральные кадры используются для оценки поздних отражений. Предсказанная составляющая вычитается из текущего спектра.

```math
\hat S_{t,f}=X_{t,f}-\sum_{k=0}^{K-1}G_{k,f}^{*}X_{t-D-k,f}
```

Выбран рекурсивный online-подход с комплексным RLS: он использует предыдущие кадры и подходит для исследования потоковой обработки. Защитная задержка помогает отделить поздние отражения от прямого звука. Для музыкального вокала необходима отдельная проверка сохранности гармоник и транзиентов.

| Параметр | Alpha 0.2 |
|---|---|
| Prediction taps / delay | 10 / 3 кадра |
| Forgetting factor | 0.99 |
| Оценка мощности | Сглаженная мощность остатка |
| FFT / Hop | 2048 / 512 |
| Формат | Windows x64 VST3 / JUCE 8.0.6 |

**Референсы:**

- [Nakatani et al., 2010 — Speech Dereverberation Based on Variance-Normalized Delayed Linear Prediction](https://doi.org/10.1109/TASL.2010.2052251).
- [Drude et al., 2018 — NARA-WPE](https://github.com/fgnt/nara_wpe).
- [NARA-WPE — документация](https://nara-wpe.readthedocs.io/en/latest/).

## Статус разработки

Рекурсивный C++-прототип и smoke-тесты добавлены. Добавлены STFT, базовый интерфейс BLACK EDITION и VST3-интеграция. Windows CI успешно завершён; визуальный QA Alpha 0.2.1 — 6/6 PASS, звуковой QA ожидается. Заявленная задержка 2048 семплов требует измерения. Качество дереверберации и устойчивость на музыкальном вокале не подтверждены. Реализация самостоятельная; соответствие референсному алгоритму предстоит проверить.

[Research](Docs/RESEARCH.md) · [Roadmap](Docs/ROADMAP.md) · [Changelog](Docs/CHANGELOG.md)

## Сборка DSP-тестов

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## История разработки

### 11.12.2026 — ABOUT · CREDITS UPDATE

- В ABOUT добавлен единый раздел BETA TESTERS: ДЕЛИКЕЙТ, HNOEA, GOTHSCARE, СТАС YO YO.
- Имена открывают соответствующие профили SoundCloud или Instagram; добавлена кнопка DEVELOPER / SOUNDCLOUD для связи с разработчиком.
- Компоновка ABOUT обновлена без изменения размеров окна, DSP, лицензирования и номера версии.
- Статус: изменения исходников внесены; компиляция и визуальный QA ожидают подтверждения.


- Alpha 0.2: visual update, Russian tooltips, original DISSONANCE controls. DSP unchanged. Alpha 0.1 launch in FL Studio confirmed by user screenshot.
- Alpha 0.2 launch confirmed in FL Studio. Alpha 0.2.1: visual hotfix; audio QA deferred.
- Visual QA Alpha 0.2.1: **6/6 PASS** (user confirmed). Audio WPE QA in progress. [QA report](Docs/QA.md).
- Alpha 0.2.2: shared DISSONANCE wordmark and duplicate percent suffix fix; visual QA pending.

## Авторы

Разработка: эти разногласия · [SoundCloud](https://soundcloud.com/hollalottahash)

### B E T A · T E S T E R S

**[ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea) · [GOTHSCARE](https://soundcloud.com/huntedmydreams) · [СТАС YO YO](https://instagram.com/yunowaitmepls)**

*Благодарность за участие в тестировании и развитии проекта.*

*Special thanks for testing and supporting the development of DISSONANCE.*

© 2026 РАЗНОГЛАСИЯ

## macOS Preview — 0.2.2 ALPHA

Experimental branch `macos-preview`: macOS 11+, Universal x86_64/arm64, VST3 (FL Studio) and AU (Logic Pro). Download the format ZIPs and installer ZIP from the same successful Actions run. Extract the installer beside the original format ZIPs, verify SHA256.txt, then open Install-DISSONANCE-WPE.command (if needed, chmod +x in Terminal). Select VST3, AU or both; 0 cancels. Installation is per-user. Ad-hoc signing is not Apple notarization. Build, host and audio QA remain unconfirmed until tested.
