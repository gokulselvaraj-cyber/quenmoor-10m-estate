# Amer Reinsurance Coverage

Finance reconciles the amer reinsurance coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer reinsurance coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 10 |
| remarks | str | 120 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
