# Amer Hull Container

Finance reconciles the amer hull container totals against the ledger at the end of each period.
The nightly batch picks up open amer hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Finance team.
