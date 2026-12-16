# Baltic Storage Limit

Every change to a baltic storage limit is written to the audit table with the user id and a timestamp.
The baltic storage limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| remarks | str | 120 |
| status code | code | 3 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Reinsurance team.
