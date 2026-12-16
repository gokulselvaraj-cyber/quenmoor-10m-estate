# Iberia Reinsurance Deductible

Underwriting authority limits apply to the iberia reinsurance deductible; amounts above the limit go to a referral queue.
Every change to a iberia reinsurance deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
