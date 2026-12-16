# Nordic1Marine Insured

Every change to a nordic1marine insured is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1marine insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
