# Baltic Marine Container

The nightly batch picks up open baltic marine container records and carries them into the bordereau extract.
Every change to a baltic marine container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
