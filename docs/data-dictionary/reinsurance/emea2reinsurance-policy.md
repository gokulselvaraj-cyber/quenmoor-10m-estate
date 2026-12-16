# Emea2Reinsurance Policy

Underwriting authority limits apply to the emea2reinsurance policy; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2reinsurance policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Claims team.
