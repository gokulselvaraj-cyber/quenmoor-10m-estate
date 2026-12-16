# Iberia Liability Inspection

The nightly batch picks up open iberia liability inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia liability inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Operations team.
