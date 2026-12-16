# Apac1Reinsurance Port

Underwriting authority limits apply to the apac1reinsurance port; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
