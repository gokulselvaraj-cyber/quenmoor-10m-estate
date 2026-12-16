# Amer1Marine Claim

Every change to a amer1marine claim is written to the audit table with the user id and a timestamp.
The amer1marine claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Claims team.
