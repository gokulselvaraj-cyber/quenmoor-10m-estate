# Nordic Hull Reconciliation

Every change to a nordic hull reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic hull reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
