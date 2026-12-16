# Gulf Liability Rate

The gulf liability rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf liability rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Claims team.
