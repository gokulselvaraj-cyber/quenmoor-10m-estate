# Iberia Storage Instalment

Every change to a iberia storage instalment is written to the audit table with the user id and a timestamp.
The iberia storage instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Claims team.
