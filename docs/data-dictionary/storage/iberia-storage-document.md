# Iberia Storage Document

Underwriting authority limits apply to the iberia storage document; amounts above the limit go to a referral queue.
Finance reconciles the iberia storage document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |

Owner: Underwriting team.
