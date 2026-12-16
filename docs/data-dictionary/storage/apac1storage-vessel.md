# Apac1Storage Vessel

Underwriting authority limits apply to the apac1storage vessel; amounts above the limit go to a referral queue.
The apac1storage vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Finance team.
