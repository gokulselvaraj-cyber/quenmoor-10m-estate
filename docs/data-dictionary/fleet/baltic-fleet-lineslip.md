# Baltic Fleet Lineslip

Underwriting authority limits apply to the baltic fleet lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic fleet lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| effective date | date | 8 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Claims team.
