# Amer1Hull Commission

The amer1hull commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1hull commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| line count | int | 5 |
| country code | code | 2 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
