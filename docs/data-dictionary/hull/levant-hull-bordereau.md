# Levant Hull Bordereau

Every change to a levant hull bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant hull bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
