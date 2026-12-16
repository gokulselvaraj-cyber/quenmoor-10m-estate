# Emea2Broker Renewal

The nightly batch picks up open emea2broker renewal records and carries them into the bordereau extract.
The emea2broker renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| country code | code | 2 |
| priority | int | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.
