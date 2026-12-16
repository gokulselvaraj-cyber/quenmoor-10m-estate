# Emea Marine Audit

Every change to a emea marine audit is written to the audit table with the user id and a timestamp.
Finance reconciles the emea marine audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| insured name | str | 60 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| contact email | str | 80 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
