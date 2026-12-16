# Nordic1Reinsurance Audit

The nordic1reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1reinsurance audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Operations team.
