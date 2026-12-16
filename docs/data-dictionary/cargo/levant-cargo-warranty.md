# Levant Cargo Warranty

Underwriting authority limits apply to the levant cargo warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open levant cargo warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| status code | code | 3 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Reinsurance team.
