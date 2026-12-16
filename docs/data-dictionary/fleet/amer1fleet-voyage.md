# Amer1Fleet Voyage

Every change to a amer1fleet voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1fleet voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Operations team.
