# Emea Storage Bordereau

Finance reconciles the emea storage bordereau totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea storage bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| settlement date | date | 8 |
| created by | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| status code | code | 3 |

Owner: Claims team.
