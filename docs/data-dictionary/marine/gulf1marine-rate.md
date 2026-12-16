# Gulf1Marine Rate

Finance reconciles the gulf1marine rate totals against the ledger at the end of each period.
Every change to a gulf1marine rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
