# Levant Reinsurance Exposure

The levant reinsurance exposure is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant reinsurance exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Claims team.
