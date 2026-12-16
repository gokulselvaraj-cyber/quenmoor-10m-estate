# Baltic Fleet Allocation

Underwriting authority limits apply to the baltic fleet allocation; amounts above the limit go to a referral queue.
The baltic fleet allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
