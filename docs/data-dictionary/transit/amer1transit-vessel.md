# Amer1Transit Vessel

Underwriting authority limits apply to the amer1transit vessel; amounts above the limit go to a referral queue.
The amer1transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| status code | code | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
