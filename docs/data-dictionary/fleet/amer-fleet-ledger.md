# Amer Fleet Ledger

Every change to a amer fleet ledger is written to the audit table with the user id and a timestamp.
Finance reconciles the amer fleet ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| priority | int | 3 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| country code | code | 2 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Claims team.
