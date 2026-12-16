# Amer Liability Claim

Finance reconciles the amer liability claim totals against the ledger at the end of each period.
The amer liability claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
