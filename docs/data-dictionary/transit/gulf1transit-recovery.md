# Gulf1Transit Recovery

The gulf1transit recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1transit recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Operations team.
