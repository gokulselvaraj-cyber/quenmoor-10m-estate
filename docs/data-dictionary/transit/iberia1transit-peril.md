# Iberia1Transit Peril

The nightly batch picks up open iberia1transit peril records and carries them into the bordereau extract.
The iberia1transit peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
