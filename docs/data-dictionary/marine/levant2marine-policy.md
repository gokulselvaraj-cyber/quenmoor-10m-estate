# Levant2Marine Policy

Every change to a levant2marine policy is written to the audit table with the user id and a timestamp.
The levant2marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| status code | code | 3 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
