# Iberia1Reinsurance Port

Underwriting authority limits apply to the iberia1reinsurance port; amounts above the limit go to a referral queue.
The iberia1reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |

Owner: Finance team.
