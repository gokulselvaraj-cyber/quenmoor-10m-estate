# Levant Broker Salvage

Underwriting authority limits apply to the levant broker salvage; amounts above the limit go to a referral queue.
The levant broker salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Reinsurance team.
