# Levant Offshore Incident

Underwriting authority limits apply to the levant offshore incident; amounts above the limit go to a referral queue.
The nightly batch picks up open levant offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| currency code | code | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Claims team.
