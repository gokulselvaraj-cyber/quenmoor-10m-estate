# Emea Cargo Cancellation

The nightly batch picks up open emea cargo cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea cargo cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
