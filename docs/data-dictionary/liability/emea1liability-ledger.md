# Emea1Liability Ledger

The nightly batch picks up open emea1liability ledger records and carries them into the bordereau extract.
Finance reconciles the emea1liability ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
