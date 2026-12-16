# Iberia Transit Reconciliation

The nightly batch picks up open iberia transit reconciliation records and carries them into the bordereau extract.
Every change to a iberia transit reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Reinsurance team.
