# Amer Offshore Slip

The amer offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer offshore slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| created by | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.
