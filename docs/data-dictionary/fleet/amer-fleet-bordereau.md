# Amer Fleet Bordereau

Finance reconciles the amer fleet bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer fleet bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| priority | int | 3 |
| country code | code | 2 |
| contact email | str | 80 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Claims team.
