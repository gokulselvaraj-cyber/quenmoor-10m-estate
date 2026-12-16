# Gulf Liability Vessel

The gulf liability vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf liability vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Finance team.
