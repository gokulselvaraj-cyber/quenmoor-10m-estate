# Apac1Inland Adjuster

The apac1inland adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
