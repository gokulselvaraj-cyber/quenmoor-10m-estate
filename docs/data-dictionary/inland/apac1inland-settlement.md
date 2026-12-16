# Apac1Inland Settlement

Underwriting authority limits apply to the apac1inland settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1inland settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Finance team.
