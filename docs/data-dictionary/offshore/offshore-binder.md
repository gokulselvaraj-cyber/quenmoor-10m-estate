# Offshore Binder

The offshore binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| created by | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
