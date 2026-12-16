# Amer1Liability Peril

Finance reconciles the amer1liability peril totals against the ledger at the end of each period.
The nightly batch picks up open amer1liability peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| remarks | str | 120 |
| line count | int | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| status code | code | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
