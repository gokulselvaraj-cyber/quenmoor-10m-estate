# Amer Marine Recovery

The nightly batch picks up open amer marine recovery records and carries them into the bordereau extract.
Finance reconciles the amer marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
