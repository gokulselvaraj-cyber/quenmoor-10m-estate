# Nordic Hull Settlement

The nordic hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic hull settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
