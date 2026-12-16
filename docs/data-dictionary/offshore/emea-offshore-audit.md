# Emea Offshore Audit

Every change to a emea offshore audit is written to the audit table with the user id and a timestamp.
The emea offshore audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Operations team.
