# Gulf1Transit Binder

Every change to a gulf1transit binder is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1transit binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Underwriting team.
