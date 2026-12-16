# Iberia1Marine Port

Every change to a iberia1marine port is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1marine port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
