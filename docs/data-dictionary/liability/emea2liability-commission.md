# Emea2Liability Commission

Underwriting authority limits apply to the emea2liability commission; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2liability commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| status code | code | 3 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Claims team.
