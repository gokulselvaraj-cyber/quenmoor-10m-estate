# Levant2Inland Statement

Underwriting authority limits apply to the levant2inland statement; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2inland statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Operations team.
