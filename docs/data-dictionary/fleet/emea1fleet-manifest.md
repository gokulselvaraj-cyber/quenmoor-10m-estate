# Emea1Fleet Manifest

Every change to a emea1fleet manifest is written to the audit table with the user id and a timestamp.
The emea1fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Operations team.
