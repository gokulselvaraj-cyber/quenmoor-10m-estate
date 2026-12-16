# Iberia Transit Surveyor

The iberia transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia transit surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| status code | code | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
