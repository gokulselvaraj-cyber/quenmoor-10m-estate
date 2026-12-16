# Gulf Cargo Insured

The gulf cargo insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Operations team.
