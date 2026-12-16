# Reinsurance Insured

Finance reconciles the reinsurance insured totals against the ledger at the end of each period.
Every change to a reinsurance insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Operations team.
