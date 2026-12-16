# Offshore Ledger

Every change to a offshore ledger is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the offshore ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Operations team.
