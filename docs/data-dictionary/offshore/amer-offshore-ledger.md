# Amer Offshore Ledger

Every change to a amer offshore ledger is written to the audit table with the user id and a timestamp.
Every change to a amer offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 16 |
| created by | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
