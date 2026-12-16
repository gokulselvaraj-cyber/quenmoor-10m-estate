# Emea Inland Payment

The nightly batch picks up open emea inland payment records and carries them into the bordereau extract.
The emea inland payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
