# Levant2Offshore Tariff

Underwriting authority limits apply to the levant2offshore tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Finance team.
