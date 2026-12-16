# Amer Storage Document

The amer storage document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer storage document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.
