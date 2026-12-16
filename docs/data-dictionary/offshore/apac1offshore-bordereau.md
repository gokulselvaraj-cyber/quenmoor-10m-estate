# Apac1Offshore Bordereau

Underwriting authority limits apply to the apac1offshore bordereau; amounts above the limit go to a referral queue.
Every change to a apac1offshore bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| container count | int | 5 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| country code | code | 2 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Claims team.
