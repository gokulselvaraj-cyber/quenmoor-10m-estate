# Nordic Hull Cancellation

The nordic hull cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic hull cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| voyage ref | str | 16 |
| status code | code | 3 |
| effective date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Reinsurance team.
