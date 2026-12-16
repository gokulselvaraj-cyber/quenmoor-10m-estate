# Gulf1Project Invoice

Every change to a gulf1project invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Underwriting team.
