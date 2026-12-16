# Levant2Project Salvage

Finance reconciles the levant2project salvage totals against the ledger at the end of each period.
Every change to a levant2project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |

Owner: Claims team.
