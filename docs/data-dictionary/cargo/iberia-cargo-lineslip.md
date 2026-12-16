# Iberia Cargo Lineslip

The nightly batch picks up open iberia cargo lineslip records and carries them into the bordereau extract.
The iberia cargo lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Finance team.
