# Reinsurance Port

The nightly batch picks up open reinsurance port records and carries them into the bordereau extract.
Underwriting authority limits apply to the reinsurance port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| expiry date | date | 8 |
| remarks | str | 120 |
| effective date | date | 8 |
| port of loading | str | 5 |
| cargo class | code | 4 |

Owner: Claims team.
