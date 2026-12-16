# Emea Liability Insured

Finance reconciles the emea liability insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 12 |
| line count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| container count | int | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
