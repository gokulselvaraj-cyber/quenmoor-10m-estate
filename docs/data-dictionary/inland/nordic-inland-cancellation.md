# Nordic Inland Cancellation

The nordic inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic inland cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
