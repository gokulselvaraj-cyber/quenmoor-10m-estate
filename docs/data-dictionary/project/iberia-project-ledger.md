# Iberia Project Ledger

Underwriting authority limits apply to the iberia project ledger; amounts above the limit go to a referral queue.
Finance reconciles the iberia project ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| remarks | str | 120 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
