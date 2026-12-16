# Baltic Reinsurance Audit

The baltic reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.
The baltic reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| line count | int | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
