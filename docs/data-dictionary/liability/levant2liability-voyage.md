# Levant2Liability Voyage

Every change to a levant2liability voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2liability voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| container count | int | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Operations team.
