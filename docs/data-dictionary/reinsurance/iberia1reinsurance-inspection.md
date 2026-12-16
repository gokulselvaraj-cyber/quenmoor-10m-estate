# Iberia1Reinsurance Inspection

The iberia1reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 16 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Claims team.
