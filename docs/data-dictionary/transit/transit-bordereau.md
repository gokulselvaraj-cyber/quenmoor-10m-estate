# Transit Bordereau

Every change to a transit bordereau is written to the audit table with the user id and a timestamp.
The transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
