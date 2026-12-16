# Amer Inland Renewal

Every change to a amer inland renewal is written to the audit table with the user id and a timestamp.
The amer inland renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Claims team.
