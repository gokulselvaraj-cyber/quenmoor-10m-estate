# Levant2Fleet Cancellation

The levant2fleet cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2fleet cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Operations team.
