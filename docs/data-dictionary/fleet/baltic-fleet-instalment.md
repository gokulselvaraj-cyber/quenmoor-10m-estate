# Baltic Fleet Instalment

The baltic fleet instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic fleet instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| insured name | str | 60 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
