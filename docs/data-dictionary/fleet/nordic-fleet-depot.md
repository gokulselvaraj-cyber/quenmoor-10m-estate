# Nordic Fleet Depot

Every change to a nordic fleet depot is written to the audit table with the user id and a timestamp.
The nordic fleet depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
