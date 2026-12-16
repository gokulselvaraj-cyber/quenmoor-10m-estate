# Amer1Storage Currency

The amer1storage currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1storage currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| effective date | date | 8 |
| currency code | code | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
