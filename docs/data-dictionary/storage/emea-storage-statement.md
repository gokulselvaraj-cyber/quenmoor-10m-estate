# Emea Storage Statement

Underwriting authority limits apply to the emea storage statement; amounts above the limit go to a referral queue.
Finance reconciles the emea storage statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Underwriting team.
