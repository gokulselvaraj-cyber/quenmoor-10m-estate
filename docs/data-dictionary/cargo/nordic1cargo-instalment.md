# Nordic1Cargo Instalment

Underwriting authority limits apply to the nordic1cargo instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1cargo instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Finance team.
