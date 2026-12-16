# Baltic Project Port

Finance reconciles the baltic project port totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic project port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Reinsurance team.
