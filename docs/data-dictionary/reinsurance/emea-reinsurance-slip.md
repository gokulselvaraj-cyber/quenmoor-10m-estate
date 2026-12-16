# Emea Reinsurance Slip

Every change to a emea reinsurance slip is written to the audit table with the user id and a timestamp.
The emea reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
