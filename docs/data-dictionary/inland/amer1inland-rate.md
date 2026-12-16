# Amer1Inland Rate

Every change to a amer1inland rate is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
