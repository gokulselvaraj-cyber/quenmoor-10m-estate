# Emea2Project Voyage

Finance reconciles the emea2project voyage totals against the ledger at the end of each period.
The emea2project voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Operations team.
