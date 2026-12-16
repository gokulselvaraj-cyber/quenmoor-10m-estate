# Iberia Transit Quote

The nightly batch picks up open iberia transit quote records and carries them into the bordereau extract.
The iberia transit quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 10 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| created by | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Finance team.
