# Baltic Marine Hold

Every change to a baltic marine hold is written to the audit table with the user id and a timestamp.
Every change to a baltic marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
