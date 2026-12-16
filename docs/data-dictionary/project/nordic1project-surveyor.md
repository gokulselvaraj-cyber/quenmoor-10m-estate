# Nordic1Project Surveyor

The nordic1project surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1project surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| peril code | code | 4 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Claims team.
