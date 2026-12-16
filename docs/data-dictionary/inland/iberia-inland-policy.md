# Iberia Inland Policy

The iberia inland policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia inland policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
