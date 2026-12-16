# Iberia Broker Reconciliation

Every change to a iberia broker reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia broker reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| created ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Claims team.
