# Amer1Transit Accumulation

Underwriting authority limits apply to the amer1transit accumulation; amounts above the limit go to a referral queue.
The amer1transit accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
