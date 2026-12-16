# Apac Project Certificate

Finance reconciles the apac project certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac project certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
