# Baltic Storage Instalment

The nightly batch picks up open baltic storage instalment records and carries them into the bordereau extract.
The nightly batch picks up open baltic storage instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Operations team.
