# Iberia1Storage Carrier

The iberia1storage carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
