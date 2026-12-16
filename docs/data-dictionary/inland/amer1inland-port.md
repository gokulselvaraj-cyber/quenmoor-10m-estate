# Amer1Inland Port

The amer1inland port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1inland port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| peril code | code | 4 |
| status code | code | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
