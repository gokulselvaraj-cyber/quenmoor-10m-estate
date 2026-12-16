# Baltic Fleet Slip

Underwriting authority limits apply to the baltic fleet slip; amounts above the limit go to a referral queue.
Every change to a baltic fleet slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
