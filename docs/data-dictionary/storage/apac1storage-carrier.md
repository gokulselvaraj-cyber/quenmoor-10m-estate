# Apac1Storage Carrier

Underwriting authority limits apply to the apac1storage carrier; amounts above the limit go to a referral queue.
Every change to a apac1storage carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Underwriting team.
