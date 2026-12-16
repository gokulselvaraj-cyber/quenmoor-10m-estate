# Apac1Fleet Limit

Underwriting authority limits apply to the apac1fleet limit; amounts above the limit go to a referral queue.
The apac1fleet limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.
