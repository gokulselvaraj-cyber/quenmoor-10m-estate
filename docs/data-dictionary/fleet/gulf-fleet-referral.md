# Gulf Fleet Referral

The gulf fleet referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf fleet referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| port of discharge | str | 5 |
| status code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Finance team.
