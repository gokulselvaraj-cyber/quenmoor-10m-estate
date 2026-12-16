# Gulf Hull Endorsement

Underwriting authority limits apply to the gulf hull endorsement; amounts above the limit go to a referral queue.
The gulf hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| contact email | str | 80 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Finance team.
