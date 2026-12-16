# Broker Deductible

The nightly batch picks up open broker deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the broker deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Finance team.
