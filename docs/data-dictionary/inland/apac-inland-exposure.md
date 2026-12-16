# Apac Inland Exposure

The apac inland exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
