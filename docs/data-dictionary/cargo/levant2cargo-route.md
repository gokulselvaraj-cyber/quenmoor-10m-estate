# Levant2Cargo Route

Every change to a levant2cargo route is written to the audit table with the user id and a timestamp.
The levant2cargo route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
