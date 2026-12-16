# Levant2Cargo Exposure

Underwriting authority limits apply to the levant2cargo exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 10 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
