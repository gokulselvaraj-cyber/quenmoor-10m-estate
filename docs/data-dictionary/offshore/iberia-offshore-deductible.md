# Iberia Offshore Deductible

The iberia offshore deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
