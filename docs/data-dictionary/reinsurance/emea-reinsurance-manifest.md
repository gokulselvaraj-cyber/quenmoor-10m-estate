# Emea Reinsurance Manifest

The nightly batch picks up open emea reinsurance manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea reinsurance manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| line count | int | 5 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Claims team.
