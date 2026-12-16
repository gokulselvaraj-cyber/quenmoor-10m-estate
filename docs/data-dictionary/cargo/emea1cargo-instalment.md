# Emea1Cargo Instalment

Finance reconciles the emea1cargo instalment totals against the ledger at the end of each period.
Every change to a emea1cargo instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| priority | int | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Finance team.
