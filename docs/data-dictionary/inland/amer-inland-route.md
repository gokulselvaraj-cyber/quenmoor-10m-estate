# Amer Inland Route

Finance reconciles the amer inland route totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
