# Levant Cargo Currency

Finance reconciles the levant cargo currency totals against the ledger at the end of each period.
Every change to a levant cargo currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.
