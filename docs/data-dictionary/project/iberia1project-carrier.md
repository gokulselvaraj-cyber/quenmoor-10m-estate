# Iberia1Project Carrier

Finance reconciles the iberia1project carrier totals against the ledger at the end of each period.
The iberia1project carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| broker ref | str | 14 |
| effective date | date | 8 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Operations team.
