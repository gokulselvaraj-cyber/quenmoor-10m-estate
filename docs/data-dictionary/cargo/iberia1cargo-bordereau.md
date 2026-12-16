# Iberia1Cargo Bordereau

Finance reconciles the iberia1cargo bordereau totals against the ledger at the end of each period.
Every change to a iberia1cargo bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Underwriting team.
