# Amer Cargo Limit

The amer cargo limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer cargo limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Finance team.
