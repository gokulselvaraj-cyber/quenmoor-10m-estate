# Iberia Transit Peril

Underwriting authority limits apply to the iberia transit peril; amounts above the limit go to a referral queue.
The iberia transit peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 16 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Finance team.
