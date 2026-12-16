# Nordic Project Cession

The nightly batch picks up open nordic project cession records and carries them into the bordereau extract.
Finance reconciles the nordic project cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Finance team.
