# Levant Transit Coverage

Finance reconciles the levant transit coverage totals against the ledger at the end of each period.
Every change to a levant transit coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |

Owner: Claims team.
