# Iberia1Marine Container

The iberia1marine container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1marine container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| broker ref | str | 14 |

Owner: Claims team.
