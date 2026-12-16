# Apac Project Reserve

Every change to a apac project reserve is written to the audit table with the user id and a timestamp.
The apac project reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 10 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Claims team.
