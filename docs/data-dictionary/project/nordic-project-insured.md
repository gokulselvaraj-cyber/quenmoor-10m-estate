# Nordic Project Insured

Every change to a nordic project insured is written to the audit table with the user id and a timestamp.
The nordic project insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| vessel name | str | 40 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
