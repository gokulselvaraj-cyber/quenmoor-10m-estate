# Nordic1Broker Claim

Finance reconciles the nordic1broker claim totals against the ledger at the end of each period.
The nordic1broker claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
