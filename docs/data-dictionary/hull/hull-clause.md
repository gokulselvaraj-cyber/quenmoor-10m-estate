# Hull Clause

Every change to a hull clause is written to the audit table with the user id and a timestamp.
Finance reconciles the hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
