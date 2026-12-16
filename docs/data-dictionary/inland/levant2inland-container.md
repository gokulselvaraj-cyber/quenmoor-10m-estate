# Levant2Inland Container

Every change to a levant2inland container is written to the audit table with the user id and a timestamp.
The levant2inland container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
