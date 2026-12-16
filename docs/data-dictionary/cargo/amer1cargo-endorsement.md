# Amer1Cargo Endorsement

The amer1cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.
The amer1cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
