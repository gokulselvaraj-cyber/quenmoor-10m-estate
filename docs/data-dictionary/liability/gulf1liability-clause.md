# Gulf1Liability Clause

The gulf1liability clause is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1liability clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
