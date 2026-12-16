# Gulf1Project Slip

Every change to a gulf1project slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.
