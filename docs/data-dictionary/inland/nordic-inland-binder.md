# Nordic Inland Binder

Every change to a nordic inland binder is written to the audit table with the user id and a timestamp.
Every change to a nordic inland binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Finance team.
