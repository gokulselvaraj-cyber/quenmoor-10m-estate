# Nordic1Reinsurance Binder

Every change to a nordic1reinsurance binder is written to the audit table with the user id and a timestamp.
The nordic1reinsurance binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
