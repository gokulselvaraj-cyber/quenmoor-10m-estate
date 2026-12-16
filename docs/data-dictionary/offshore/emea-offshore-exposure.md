# Emea Offshore Exposure

The emea offshore exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea offshore exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
