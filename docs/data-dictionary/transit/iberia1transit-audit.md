# Iberia1Transit Audit

The nightly batch picks up open iberia1transit audit records and carries them into the bordereau extract.
The nightly batch picks up open iberia1transit audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
