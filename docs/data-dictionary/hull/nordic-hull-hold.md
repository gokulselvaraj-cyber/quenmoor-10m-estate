# Nordic Hull Hold

The nightly batch picks up open nordic hull hold records and carries them into the bordereau extract.
Every change to a nordic hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Operations team.
