# Levant2Storage Retrocession

Underwriting authority limits apply to the levant2storage retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2storage retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Finance team.
