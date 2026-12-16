# Iberia Inland Settlement

Every change to a iberia inland settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia inland settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Underwriting team.
