# Change Log

All notable changes will be documented in this file.

## Head

## 1.2.1 &ndash; 2026-12-10

### Added

* Send test order when execution stream connects (#667)

### Fixed

* Mising protocol ping for execution WS (#666)

## 1.2.0 &ndash; 2026-11-14

### Changed

* Drop `--ws_api` (#658)
* Support exchange's new microsecond time precision (#656)

## 1.1.9 &ndash; 2026-10-18

### Fixed

* Support `PostOnly` orders (#646)

## 1.1.8 &ndash; 2026-09-04

### Changed

* Exchange logon policy (experimental) (#625)

## 1.1.7 &ndash; 2026-08-08

## 1.1.6 &ndash; 2026-07-08

### Removed

* BREAKING CHANGE: Remove default URIs (#611)

### Changed

* BREAKING CHANGE: ClOrdID now using 3 bits for API and 3 bits for instance number (#607)

## 1.1.5 &ndash; 2026-06-06

### Fixed

* JSON parser failed to process escaped unicode characters (#594)

## 1.1.4 &ndash; 2026-04-20

## 1.1.3 &ndash; 2026-03-12

## 1.1.2 &ndash; 2026-02-08

### Fixed

* Gateway instance number derived derived from `--api` (#550)

## 1.1.1 &ndash; 2025-12-14

### Added

* Add WS execution support (#533)

## 1.1.0 &ndash; 2025-11-22

## 1.0.9 &ndash; 2025-09-26

### Fixed

* HTTP response with status code 503 (service unavailable) should map to `RequestStatus::REJECTED` (#522)

## 1.0.8 &ndash; 2025-08-16

## 1.0.7 &ndash; 2025-07-02

### Changed

* `ReferenceData.min_trade_vol` (#509)

## 1.0.6 &ndash; 2025-05-16

## 1.0.5 &ndash; 2025-03-26

## 1.0.4 &ndash; 2024-12-30

## 1.0.3 &ndash; 2024-11-26

## 1.0.2 &ndash; 2024-07-14

## 1.0.1 &ndash; 2024-04-14

## 1.0.0 &ndash; 2024-03-16

## 0.9.9 &ndash; 2024-01-28

## 0.9.8 &ndash; 2023-11-20

## 0.9.7 &ndash; 2023-09-18

## 0.9.6 &ndash; 2023-07-22

## 0.9.5 &ndash; 2023-06-12

## 0.9.4 &ndash; 2023-05-04

## 0.9.3 &ndash; 2023-03-20

## 0.9.2 &ndash; 2023-02-22

## 0.9.1 &ndash; 2023-01-12

## 0.9.0 &ndash; 2022-12-22

### Changed

* Upgrade to the v3 exchange protocol + support accounts/orders (#300)

## 0.8.9 &ndash; 2022-11-14

## 0.8.8 &ndash; 2022-10-04

## 0.8.7 &ndash; 2022-08-22

## 0.8.6 &ndash; 2022-07-18

## 0.8.5 &ndash; 2022-06-06

### Changed

* Market data support for `--net_disconnect_on_idle_timeout`.

## 0.8.4 &ndash; 2022-05-14

## 0.8.3 &ndash; 2022-03-22

## 0.8.2 &ndash; 2022-02-18

## 0.8.1 &ndash; 2022-01-16

## 0.8.0 &ndash; 2022-01-12
