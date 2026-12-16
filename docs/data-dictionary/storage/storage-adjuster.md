# Storage Adjuster

The storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open storage adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Operations team.
