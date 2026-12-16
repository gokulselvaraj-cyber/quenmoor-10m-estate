# Baltic Storage Cancellation

The baltic storage cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic storage cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
