# Nordic1Marine Depot

The nordic1marine depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1marine depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Claims team.
