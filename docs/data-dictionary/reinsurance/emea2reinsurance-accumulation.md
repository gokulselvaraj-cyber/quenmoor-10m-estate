# Emea2Reinsurance Accumulation

Underwriting authority limits apply to the emea2reinsurance accumulation; amounts above the limit go to a referral queue.
The emea2reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Finance team.
