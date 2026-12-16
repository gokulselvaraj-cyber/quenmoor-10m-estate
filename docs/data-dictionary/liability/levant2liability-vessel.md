# Levant2Liability Vessel

Underwriting authority limits apply to the levant2liability vessel; amounts above the limit go to a referral queue.
Finance reconciles the levant2liability vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| container count | int | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
