# Amer1Inland Instalment

Underwriting authority limits apply to the amer1inland instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1inland instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Finance team.
