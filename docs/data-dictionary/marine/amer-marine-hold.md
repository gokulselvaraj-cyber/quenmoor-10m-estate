# Amer Marine Hold

The nightly batch picks up open amer marine hold records and carries them into the bordereau extract.
Finance reconciles the amer marine hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Underwriting team.
