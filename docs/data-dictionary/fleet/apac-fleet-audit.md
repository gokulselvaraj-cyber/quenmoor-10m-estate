# Apac Fleet Audit

Every change to a apac fleet audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Claims team.
