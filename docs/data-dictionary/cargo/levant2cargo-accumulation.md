# Levant2Cargo Accumulation

The nightly batch picks up open levant2cargo accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2cargo accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Claims team.
