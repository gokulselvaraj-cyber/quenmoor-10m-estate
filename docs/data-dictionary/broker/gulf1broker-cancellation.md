# Gulf1Broker Cancellation

Every change to a gulf1broker cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1broker cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
