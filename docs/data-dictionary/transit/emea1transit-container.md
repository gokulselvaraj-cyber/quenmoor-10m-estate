# Emea1Transit Container

Underwriting authority limits apply to the emea1transit container; amounts above the limit go to a referral queue.
The emea1transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| broker ref | str | 14 |
| line count | int | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Finance team.
