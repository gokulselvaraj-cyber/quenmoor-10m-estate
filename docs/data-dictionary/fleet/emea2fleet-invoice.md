# Emea2Fleet Invoice

Every change to a emea2fleet invoice is written to the audit table with the user id and a timestamp.
The emea2fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Finance team.
