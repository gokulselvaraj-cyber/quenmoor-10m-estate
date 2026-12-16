# Iberia1Transit Carrier

The iberia1transit carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1transit carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.
