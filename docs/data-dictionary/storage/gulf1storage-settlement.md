# Gulf1Storage Settlement

The nightly batch picks up open gulf1storage settlement records and carries them into the bordereau extract.
The gulf1storage settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
