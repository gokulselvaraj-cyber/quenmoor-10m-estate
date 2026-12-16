# Gulf1Marine Lineslip

Every change to a gulf1marine lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
