# Levant Broker Exclusion

Underwriting authority limits apply to the levant broker exclusion; amounts above the limit go to a referral queue.
Finance reconciles the levant broker exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
