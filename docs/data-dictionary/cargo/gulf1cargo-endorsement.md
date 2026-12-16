# Gulf1Cargo Endorsement

Every change to a gulf1cargo endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1cargo endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Underwriting team.
