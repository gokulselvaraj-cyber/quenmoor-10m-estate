# Amer Inland Peril

The nightly batch picks up open amer inland peril records and carries them into the bordereau extract.
Finance reconciles the amer inland peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Underwriting team.
