# Baltic Liability Referral

Underwriting authority limits apply to the baltic liability referral; amounts above the limit go to a referral queue.
Every change to a baltic liability referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Claims team.
