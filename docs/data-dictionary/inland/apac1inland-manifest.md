# Apac1Inland Manifest

Every change to a apac1inland manifest is written to the audit table with the user id and a timestamp.
The apac1inland manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
