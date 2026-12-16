# Emea2Cargo Audit

Underwriting authority limits apply to the emea2cargo audit; amounts above the limit go to a referral queue.
The emea2cargo audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
