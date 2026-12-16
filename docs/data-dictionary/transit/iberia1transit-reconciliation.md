# Iberia1Transit Reconciliation

Every change to a iberia1transit reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1transit reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Operations team.
