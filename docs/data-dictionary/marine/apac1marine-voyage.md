# Apac1Marine Voyage

Every change to a apac1marine voyage is written to the audit table with the user id and a timestamp.
The apac1marine voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Underwriting team.
