# Emea1Reinsurance Slip

Finance reconciles the emea1reinsurance slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1reinsurance slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| insured name | str | 60 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
