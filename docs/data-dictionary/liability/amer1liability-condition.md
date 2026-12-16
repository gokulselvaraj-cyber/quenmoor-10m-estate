# Amer1Liability Condition

The nightly batch picks up open amer1liability condition records and carries them into the bordereau extract.
The amer1liability condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |

Owner: Reinsurance team.
