# Gulf Project Reserve

Finance reconciles the gulf project reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 16 |
| cargo class | code | 4 |
| status code | code | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Claims team.
