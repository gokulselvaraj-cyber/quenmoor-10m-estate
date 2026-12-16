# Levant Inland Cancellation

Underwriting authority limits apply to the levant inland cancellation; amounts above the limit go to a referral queue.
The levant inland cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 10 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
