# Baltic Cargo Bordereau

Underwriting authority limits apply to the baltic cargo bordereau; amounts above the limit go to a referral queue.
Every change to a baltic cargo bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
