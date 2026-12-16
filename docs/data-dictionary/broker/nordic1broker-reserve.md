# Nordic1Broker Reserve

The nordic1broker reserve is created when the broker binds cover and is closed once the final settlement is posted.
The nordic1broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| container count | int | 5 |
| vessel name | str | 40 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
