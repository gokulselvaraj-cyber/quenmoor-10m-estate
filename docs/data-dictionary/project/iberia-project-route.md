# Iberia Project Route

Underwriting authority limits apply to the iberia project route; amounts above the limit go to a referral queue.
The iberia project route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Finance team.
