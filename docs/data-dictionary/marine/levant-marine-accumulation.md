# Levant Marine Accumulation

Underwriting authority limits apply to the levant marine accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant marine accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Operations team.
