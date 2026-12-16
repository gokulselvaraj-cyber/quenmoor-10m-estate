# Gulf Reinsurance Audit

Finance reconciles the gulf reinsurance audit totals against the ledger at the end of each period.
The gulf reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Reinsurance team.
