# Gulf Marine Limit

The nightly batch picks up open gulf marine limit records and carries them into the bordereau extract.
The gulf marine limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Underwriting team.
