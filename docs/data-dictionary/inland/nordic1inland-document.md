# Nordic1Inland Document

Underwriting authority limits apply to the nordic1inland document; amounts above the limit go to a referral queue.
Every change to a nordic1inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Claims team.
