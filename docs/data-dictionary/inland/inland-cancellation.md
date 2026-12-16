# Inland Cancellation

Underwriting authority limits apply to the inland cancellation; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the inland cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| line count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| effective date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |

Owner: Operations team.
