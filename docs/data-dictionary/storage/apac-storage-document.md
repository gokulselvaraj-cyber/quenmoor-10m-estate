# Apac Storage Document

The apac storage document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| contact email | str | 80 |
| priority | int | 3 |
| status code | code | 3 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |

Owner: Claims team.
