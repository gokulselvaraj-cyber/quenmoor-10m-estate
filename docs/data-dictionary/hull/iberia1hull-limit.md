# Iberia1Hull Limit

Underwriting authority limits apply to the iberia1hull limit; amounts above the limit go to a referral queue.
The iberia1hull limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |
| effective date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Underwriting team.
