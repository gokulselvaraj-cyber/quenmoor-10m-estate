# Amer1Transit Endorsement

Every change to a amer1transit endorsement is written to the audit table with the user id and a timestamp.
The amer1transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Operations team.
