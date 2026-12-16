# Amer Liability Voyage

Finance reconciles the amer liability voyage totals against the ledger at the end of each period.
The nightly batch picks up open amer liability voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| country code | code | 2 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
