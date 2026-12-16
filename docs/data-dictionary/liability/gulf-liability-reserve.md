# Gulf Liability Reserve

The nightly batch picks up open gulf liability reserve records and carries them into the bordereau extract.
The gulf liability reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| container count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
