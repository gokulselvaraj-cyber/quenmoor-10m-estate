# Apac1Marine Binder

The apac1marine binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1marine binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| line count | int | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
