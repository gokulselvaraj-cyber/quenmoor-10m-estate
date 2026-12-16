# Baltic Project Carrier

The baltic project carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| status code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
