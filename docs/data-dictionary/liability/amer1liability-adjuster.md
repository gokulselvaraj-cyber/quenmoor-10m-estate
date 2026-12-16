# Amer1Liability Adjuster

Every change to a amer1liability adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1liability adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created by | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Operations team.
