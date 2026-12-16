# Emea1Hull Document

The emea1hull document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| currency code | code | 3 |
| settlement date | date | 8 |
| line count | int | 5 |
| status code | code | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
