# Gulf Cargo Policy

Underwriting authority limits apply to the gulf cargo policy; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf cargo policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of loading | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Claims team.
