# Nordic1Marine Vessel

The nordic1marine vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1marine vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| status code | code | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.
