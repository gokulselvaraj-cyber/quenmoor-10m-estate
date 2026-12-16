# Iberia1Offshore Inspection

Finance reconciles the iberia1offshore inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1offshore inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
