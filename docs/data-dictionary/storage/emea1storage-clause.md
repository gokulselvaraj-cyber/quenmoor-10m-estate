# Emea1Storage Clause

The nightly batch picks up open emea1storage clause records and carries them into the bordereau extract.
Finance reconciles the emea1storage clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Claims team.
