# Emea Transit Slip

The emea transit slip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea transit slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Claims team.
