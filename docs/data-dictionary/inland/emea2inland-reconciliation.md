# Emea2Inland Reconciliation

The nightly batch picks up open emea2inland reconciliation records and carries them into the bordereau extract.
Finance reconciles the emea2inland reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Claims team.
