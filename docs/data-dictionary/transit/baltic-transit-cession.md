# Baltic Transit Cession

The baltic transit cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic transit cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
