# Storage Peril

Underwriting authority limits apply to the storage peril; amounts above the limit go to a referral queue.
Every change to a storage peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| line count | int | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Finance team.
