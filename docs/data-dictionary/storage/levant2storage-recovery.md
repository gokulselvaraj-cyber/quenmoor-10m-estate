# Levant2Storage Recovery

Underwriting authority limits apply to the levant2storage recovery; amounts above the limit go to a referral queue.
Finance reconciles the levant2storage recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| created by | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Underwriting team.
