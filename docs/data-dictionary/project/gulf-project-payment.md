# Gulf Project Payment

The gulf project payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf project payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
