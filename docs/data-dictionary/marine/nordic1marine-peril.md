# Nordic1Marine Peril

Underwriting authority limits apply to the nordic1marine peril; amounts above the limit go to a referral queue.
The nordic1marine peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Claims team.
