# Levant Reinsurance Surveyor

Finance reconciles the levant reinsurance surveyor totals against the ledger at the end of each period.
The levant reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| container count | int | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
