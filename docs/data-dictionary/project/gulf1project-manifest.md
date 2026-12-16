# Gulf1Project Manifest

The gulf1project manifest is created when the broker binds cover and is closed once the final settlement is posted.
The gulf1project manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
