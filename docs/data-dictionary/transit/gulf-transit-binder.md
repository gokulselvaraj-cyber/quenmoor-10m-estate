# Gulf Transit Binder

Every change to a gulf transit binder is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf transit binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Operations team.
