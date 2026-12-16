# Levant Transit Claim

Finance reconciles the levant transit claim totals against the ledger at the end of each period.
The levant transit claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| contact email | str | 80 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Finance team.
