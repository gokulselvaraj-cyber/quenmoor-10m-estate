# Iberia Broker Limit

Underwriting authority limits apply to the iberia broker limit; amounts above the limit go to a referral queue.
The iberia broker limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| quantity | int | 9 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
