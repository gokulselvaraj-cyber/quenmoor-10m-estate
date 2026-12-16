# Emea Storage Binder

The nightly batch picks up open emea storage binder records and carries them into the bordereau extract.
Finance reconciles the emea storage binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Claims team.
