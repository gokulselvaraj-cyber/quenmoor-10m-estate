# Levant Cargo Incident

Underwriting authority limits apply to the levant cargo incident; amounts above the limit go to a referral queue.
The nightly batch picks up open levant cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Finance team.
