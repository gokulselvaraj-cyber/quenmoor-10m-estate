# Baltic Fleet Bordereau

Underwriting authority limits apply to the baltic fleet bordereau; amounts above the limit go to a referral queue.
Every change to a baltic fleet bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| line count | int | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
