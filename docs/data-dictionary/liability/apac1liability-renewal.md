# Apac1Liability Renewal

Every change to a apac1liability renewal is written to the audit table with the user id and a timestamp.
The apac1liability renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Claims team.
