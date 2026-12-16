# Broker Clause

The nightly batch picks up open broker clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the broker clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 10 |
| priority | int | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| status code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
