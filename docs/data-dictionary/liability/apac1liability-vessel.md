# Apac1Liability Vessel

The nightly batch picks up open apac1liability vessel records and carries them into the bordereau extract.
Every change to a apac1liability vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| line count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Finance team.
