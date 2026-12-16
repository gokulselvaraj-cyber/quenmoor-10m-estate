# Nordic1Fleet Claim

The nightly batch picks up open nordic1fleet claim records and carries them into the bordereau extract.
Finance reconciles the nordic1fleet claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| priority | int | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Claims team.
