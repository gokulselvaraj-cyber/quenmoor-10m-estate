# Baltic Inland Clause

Every change to a baltic inland clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic inland clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| contact email | str | 80 |
| expiry date | date | 8 |
| line count | int | 5 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
