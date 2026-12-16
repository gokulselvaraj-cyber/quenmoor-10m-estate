# Reinsurance Accumulation

Underwriting authority limits apply to the reinsurance accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open reinsurance accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| status code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
