# Nordic Project Cancellation

The nordic project cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic project cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Underwriting team.
