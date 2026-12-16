# Gulf Offshore Lineslip

The nightly batch picks up open gulf offshore lineslip records and carries them into the bordereau extract.
The gulf offshore lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Reinsurance team.
