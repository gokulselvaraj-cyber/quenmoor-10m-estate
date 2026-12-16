# Amer1Transit Route

Underwriting authority limits apply to the amer1transit route; amounts above the limit go to a referral queue.
Finance reconciles the amer1transit route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Operations team.
