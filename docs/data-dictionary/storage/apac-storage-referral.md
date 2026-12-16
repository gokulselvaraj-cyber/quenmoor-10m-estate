# Apac Storage Referral

Underwriting authority limits apply to the apac storage referral; amounts above the limit go to a referral queue.
The nightly batch picks up open apac storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| status code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
