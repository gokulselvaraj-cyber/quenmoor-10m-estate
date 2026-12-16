# Gulf Fleet Cession

The gulf fleet cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf fleet cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Finance team.
