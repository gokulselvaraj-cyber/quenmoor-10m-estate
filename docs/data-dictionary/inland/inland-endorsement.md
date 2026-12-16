# Inland Endorsement

The nightly batch picks up open inland endorsement records and carries them into the bordereau extract.
Finance reconciles the inland endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| container count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
