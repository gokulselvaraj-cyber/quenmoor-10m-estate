# Emea1Hull Route

Finance reconciles the emea1hull route totals against the ledger at the end of each period.
Every change to a emea1hull route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Operations team.
