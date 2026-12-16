# Gulf1Marine Cancellation

Every change to a gulf1marine cancellation is written to the audit table with the user id and a timestamp.
The gulf1marine cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Finance team.
