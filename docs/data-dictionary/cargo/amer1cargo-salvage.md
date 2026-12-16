# Amer1Cargo Salvage

Finance reconciles the amer1cargo salvage totals against the ledger at the end of each period.
Every change to a amer1cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |

Owner: Claims team.
