# Gulf1Broker Reconciliation

Every change to a gulf1broker reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1broker reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| priority | int | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Reinsurance team.
