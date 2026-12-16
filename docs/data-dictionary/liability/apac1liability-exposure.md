# Apac1Liability Exposure

Every change to a apac1liability exposure is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1liability exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| currency code | code | 3 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Finance team.
