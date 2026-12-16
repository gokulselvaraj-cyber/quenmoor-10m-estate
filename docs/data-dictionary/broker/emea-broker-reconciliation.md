# Emea Broker Reconciliation

The nightly batch picks up open emea broker reconciliation records and carries them into the bordereau extract.
Finance reconciles the emea broker reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
