# Nordic Cargo Slip

The nightly batch picks up open nordic cargo slip records and carries them into the bordereau extract.
The nordic cargo slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
