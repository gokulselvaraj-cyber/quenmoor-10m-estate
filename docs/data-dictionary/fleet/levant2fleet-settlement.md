# Levant2Fleet Settlement

Underwriting authority limits apply to the levant2fleet settlement; amounts above the limit go to a referral queue.
Finance reconciles the levant2fleet settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Operations team.
