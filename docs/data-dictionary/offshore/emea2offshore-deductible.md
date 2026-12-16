# Emea2Offshore Deductible

Finance reconciles the emea2offshore deductible totals against the ledger at the end of each period.
Every change to a emea2offshore deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Operations team.
