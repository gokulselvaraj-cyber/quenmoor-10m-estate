# Iberia1Hull Instalment

Underwriting authority limits apply to the iberia1hull instalment; amounts above the limit go to a referral queue.
The iberia1hull instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Reinsurance team.
