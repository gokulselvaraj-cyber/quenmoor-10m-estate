# Iberia Storage Treaty

The nightly batch picks up open iberia storage treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| country code | code | 2 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
