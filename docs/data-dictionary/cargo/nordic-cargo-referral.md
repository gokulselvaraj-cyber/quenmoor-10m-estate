# Nordic Cargo Referral

The nordic cargo referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic cargo referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Reinsurance team.
