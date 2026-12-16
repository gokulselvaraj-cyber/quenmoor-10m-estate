# Apac Inland Cancellation

Underwriting authority limits apply to the apac inland cancellation; amounts above the limit go to a referral queue.
The apac inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Finance team.
