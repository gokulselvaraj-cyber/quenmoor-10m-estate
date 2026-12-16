# Levant Fleet Bordereau

Underwriting authority limits apply to the levant fleet bordereau; amounts above the limit go to a referral queue.
Finance reconciles the levant fleet bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| created by | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Operations team.
