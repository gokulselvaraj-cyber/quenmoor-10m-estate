# Gulf Cargo Limit

Underwriting authority limits apply to the gulf cargo limit; amounts above the limit go to a referral queue.
Finance reconciles the gulf cargo limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
