# Apac1Fleet Container

The nightly batch picks up open apac1fleet container records and carries them into the bordereau extract.
Finance reconciles the apac1fleet container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| remarks | str | 120 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Operations team.
