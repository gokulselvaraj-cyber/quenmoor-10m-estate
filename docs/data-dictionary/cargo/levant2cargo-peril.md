# Levant2Cargo Peril

The levant2cargo peril is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2cargo peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Operations team.
