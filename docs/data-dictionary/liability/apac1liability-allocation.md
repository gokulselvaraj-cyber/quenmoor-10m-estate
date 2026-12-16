# Apac1Liability Allocation

The nightly batch picks up open apac1liability allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1liability allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
