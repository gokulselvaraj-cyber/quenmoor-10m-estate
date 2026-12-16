# Levant Broker Currency

The levant broker currency is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant broker currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| line count | int | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Finance team.
