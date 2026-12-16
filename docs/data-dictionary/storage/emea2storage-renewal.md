# Emea2Storage Renewal

The emea2storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2storage renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Claims team.
