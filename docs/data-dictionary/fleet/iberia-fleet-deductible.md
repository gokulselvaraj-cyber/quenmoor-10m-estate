# Iberia Fleet Deductible

The iberia fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia fleet deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Finance team.
