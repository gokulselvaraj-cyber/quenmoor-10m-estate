# Emea Liability Depot

Underwriting authority limits apply to the emea liability depot; amounts above the limit go to a referral queue.
Every change to a emea liability depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.
