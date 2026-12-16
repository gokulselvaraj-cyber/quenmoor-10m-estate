# Iberia1Inland Invoice

The nightly batch picks up open iberia1inland invoice records and carries them into the bordereau extract.
The iberia1inland invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Operations team.
