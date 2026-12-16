# Gulf Offshore Exclusion

The gulf offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf offshore exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Finance team.
