# Amer1Reinsurance Cession

Underwriting authority limits apply to the amer1reinsurance cession; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1reinsurance cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 16 |
| treaty ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.
