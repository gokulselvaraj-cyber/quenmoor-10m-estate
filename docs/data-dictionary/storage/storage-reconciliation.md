# Storage Reconciliation

The nightly batch picks up open storage reconciliation records and carries them into the bordereau extract.
The nightly batch picks up open storage reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created ts | ts | 26 |
| created by | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
