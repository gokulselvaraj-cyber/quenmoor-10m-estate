# Nordic Fleet Manifest

Every change to a nordic fleet manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic fleet manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Finance team.
