# Emea2Marine Premium

Every change to a emea2marine premium is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
