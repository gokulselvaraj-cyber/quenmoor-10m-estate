# Iberia1Cargo Tariff

The nightly batch picks up open iberia1cargo tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1cargo tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| cargo class | code | 4 |
| remarks | str | 120 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
