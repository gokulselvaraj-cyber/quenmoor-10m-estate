# Levant Inland Salvage

The nightly batch picks up open levant inland salvage records and carries them into the bordereau extract.
Every change to a levant inland salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| line count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
