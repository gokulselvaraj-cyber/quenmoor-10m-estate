# Broker Hold

The nightly batch picks up open broker hold records and carries them into the bordereau extract.
The broker hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Claims team.
