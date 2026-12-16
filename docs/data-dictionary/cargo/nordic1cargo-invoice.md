# Nordic1Cargo Invoice

Every change to a nordic1cargo invoice is written to the audit table with the user id and a timestamp.
The nordic1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| country code | code | 2 |
| line count | int | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
