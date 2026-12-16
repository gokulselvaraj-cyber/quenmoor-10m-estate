# Nordic1Hull Reserve

Underwriting authority limits apply to the nordic1hull reserve; amounts above the limit go to a referral queue.
The nordic1hull reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
