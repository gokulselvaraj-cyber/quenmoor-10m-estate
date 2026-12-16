# Levant Inland Claim

The levant inland claim is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant inland claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Reinsurance team.
