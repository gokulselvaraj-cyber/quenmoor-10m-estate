# Nordic Cargo Reconciliation

Every change to a nordic cargo reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic cargo reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Underwriting team.
