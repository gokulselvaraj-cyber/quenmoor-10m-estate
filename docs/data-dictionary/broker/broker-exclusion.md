# Broker Exclusion

The nightly batch picks up open broker exclusion records and carries them into the bordereau extract.
The broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Operations team.
