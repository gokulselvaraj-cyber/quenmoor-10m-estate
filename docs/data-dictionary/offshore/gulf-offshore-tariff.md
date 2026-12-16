# Gulf Offshore Tariff

Every change to a gulf offshore tariff is written to the audit table with the user id and a timestamp.
The gulf offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Finance team.
