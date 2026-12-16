# Nordic Reinsurance Peril

Underwriting authority limits apply to the nordic reinsurance peril; amounts above the limit go to a referral queue.
Finance reconciles the nordic reinsurance peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
