# Iberia Cargo Bordereau

Every change to a iberia cargo bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
