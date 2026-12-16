# Nordic Project Condition

Every change to a nordic project condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic project condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
