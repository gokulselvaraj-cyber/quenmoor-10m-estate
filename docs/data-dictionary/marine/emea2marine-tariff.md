# Emea2Marine Tariff

The emea2marine tariff is created when the broker binds cover and is closed once the final settlement is posted.
The emea2marine tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Claims team.
