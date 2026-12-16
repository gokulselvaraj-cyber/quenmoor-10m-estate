# Emea1Inland Manifest

Every change to a emea1inland manifest is written to the audit table with the user id and a timestamp.
The emea1inland manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
