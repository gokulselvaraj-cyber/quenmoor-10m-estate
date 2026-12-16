# Nordic Marine Claim

Every change to a nordic marine claim is written to the audit table with the user id and a timestamp.
The nordic marine claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| country code | code | 2 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Finance team.
