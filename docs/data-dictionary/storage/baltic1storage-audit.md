# Baltic1Storage Audit

The baltic1storage audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1storage audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| status code | code | 3 |
| priority | int | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Operations team.
