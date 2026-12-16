# Baltic Fleet Exclusion

The nightly batch picks up open baltic fleet exclusion records and carries them into the bordereau extract.
The baltic fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Finance team.
