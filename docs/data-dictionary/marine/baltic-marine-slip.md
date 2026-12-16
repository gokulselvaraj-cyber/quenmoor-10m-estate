# Baltic Marine Slip

Underwriting authority limits apply to the baltic marine slip; amounts above the limit go to a referral queue.
Finance reconciles the baltic marine slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
