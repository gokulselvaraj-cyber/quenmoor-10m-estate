# Gulf Inland Referral

Every change to a gulf inland referral is written to the audit table with the user id and a timestamp.
Every change to a gulf inland referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
