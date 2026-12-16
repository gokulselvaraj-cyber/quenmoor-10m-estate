# Apac Cargo Payment

Finance reconciles the apac cargo payment totals against the ledger at the end of each period.
Every change to a apac cargo payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
