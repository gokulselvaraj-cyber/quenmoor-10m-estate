# Amer Fleet Salvage

Every change to a amer fleet salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer fleet salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| line count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Claims team.
