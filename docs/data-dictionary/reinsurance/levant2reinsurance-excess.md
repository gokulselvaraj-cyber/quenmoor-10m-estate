# Levant2Reinsurance Excess

The levant2reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2reinsurance excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Claims team.
