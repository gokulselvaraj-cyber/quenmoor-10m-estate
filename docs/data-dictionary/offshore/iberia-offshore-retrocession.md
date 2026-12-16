# Iberia Offshore Retrocession

The iberia offshore retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia offshore retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Finance team.
