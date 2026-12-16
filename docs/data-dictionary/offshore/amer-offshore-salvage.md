# Amer Offshore Salvage

The nightly batch picks up open amer offshore salvage records and carries them into the bordereau extract.
Every change to a amer offshore salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| container count | int | 5 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| country code | code | 2 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Finance team.
