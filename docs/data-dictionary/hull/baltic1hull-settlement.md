# Baltic1Hull Settlement

The baltic1hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1hull settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created by | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
