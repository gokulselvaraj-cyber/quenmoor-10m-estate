# Amer Broker Accumulation

Underwriting authority limits apply to the amer broker accumulation; amounts above the limit go to a referral queue.
The amer broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
