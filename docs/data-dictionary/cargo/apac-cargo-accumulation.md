# Apac Cargo Accumulation

Finance reconciles the apac cargo accumulation totals against the ledger at the end of each period.
Every change to a apac cargo accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| remarks | str | 120 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| country code | code | 2 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Reinsurance team.
