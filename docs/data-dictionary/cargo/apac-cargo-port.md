# Apac Cargo Port

Underwriting authority limits apply to the apac cargo port; amounts above the limit go to a referral queue.
The nightly batch picks up open apac cargo port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
