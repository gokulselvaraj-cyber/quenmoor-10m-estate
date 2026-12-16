# Gulf1Reinsurance Tariff

Every change to a gulf1reinsurance tariff is written to the audit table with the user id and a timestamp.
The gulf1reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
