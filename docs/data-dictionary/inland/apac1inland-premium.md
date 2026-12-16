# Apac1Inland Premium

The nightly batch picks up open apac1inland premium records and carries them into the bordereau extract.
The apac1inland premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| status code | code | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Claims team.
