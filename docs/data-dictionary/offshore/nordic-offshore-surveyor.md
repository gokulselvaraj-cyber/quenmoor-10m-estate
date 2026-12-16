# Nordic Offshore Surveyor

Every change to a nordic offshore surveyor is written to the audit table with the user id and a timestamp.
The nordic offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
