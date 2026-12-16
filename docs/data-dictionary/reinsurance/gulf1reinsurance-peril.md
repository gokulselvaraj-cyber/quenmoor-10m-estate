# Gulf1Reinsurance Peril

The gulf1reinsurance peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
