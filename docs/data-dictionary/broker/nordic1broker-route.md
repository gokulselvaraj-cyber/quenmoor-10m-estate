# Nordic1Broker Route

Every change to a nordic1broker route is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Underwriting team.
