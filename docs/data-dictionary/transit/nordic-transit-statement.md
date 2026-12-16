# Nordic Transit Statement

Every change to a nordic transit statement is written to the audit table with the user id and a timestamp.
The nordic transit statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| cargo class | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
