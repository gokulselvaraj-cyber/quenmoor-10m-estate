# Gulf Liability Retrocession

Finance reconciles the gulf liability retrocession totals against the ledger at the end of each period.
Every change to a gulf liability retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Claims team.
