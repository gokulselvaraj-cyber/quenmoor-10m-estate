# Baltic Offshore Payment

Finance reconciles the baltic offshore payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic offshore payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
