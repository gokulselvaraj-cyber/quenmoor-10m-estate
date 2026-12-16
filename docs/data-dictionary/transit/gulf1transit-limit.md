# Gulf1Transit Limit

The nightly batch picks up open gulf1transit limit records and carries them into the bordereau extract.
The nightly batch picks up open gulf1transit limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
