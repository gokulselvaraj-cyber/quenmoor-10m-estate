# Apac1Reinsurance Warranty

Underwriting authority limits apply to the apac1reinsurance warranty; amounts above the limit go to a referral queue.
Every change to a apac1reinsurance warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| line count | int | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |

Owner: Claims team.
