# Levant Offshore Condition

Every change to a levant offshore condition is written to the audit table with the user id and a timestamp.
The levant offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Operations team.
