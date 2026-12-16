# Nordic1Cargo Policy

The nordic1cargo policy is created when the broker binds cover and is closed once the final settlement is posted.
The nordic1cargo policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
