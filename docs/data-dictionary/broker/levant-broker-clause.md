# Levant Broker Clause

The nightly batch picks up open levant broker clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant broker clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Operations team.
