# Emea1Project Manifest

The emea1project manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1project manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Finance team.
