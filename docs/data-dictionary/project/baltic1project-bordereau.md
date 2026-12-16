# Baltic1Project Bordereau

Finance reconciles the baltic1project bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1project bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
