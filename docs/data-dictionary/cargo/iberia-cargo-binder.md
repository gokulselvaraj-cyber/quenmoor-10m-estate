# Iberia Cargo Binder

Finance reconciles the iberia cargo binder totals against the ledger at the end of each period.
Every change to a iberia cargo binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| peril code | code | 4 |
| broker ref | str | 14 |

Owner: Reinsurance team.
