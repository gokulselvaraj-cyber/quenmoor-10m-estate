# Baltic Hull Invoice

The baltic hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic hull invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| peril code | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
