# Levant2Reinsurance Limit

Underwriting authority limits apply to the levant2reinsurance limit; amounts above the limit go to a referral queue.
The levant2reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| container count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
