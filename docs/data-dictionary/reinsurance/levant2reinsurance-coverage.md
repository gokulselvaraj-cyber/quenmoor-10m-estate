# Levant2Reinsurance Coverage

The levant2reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2reinsurance coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
