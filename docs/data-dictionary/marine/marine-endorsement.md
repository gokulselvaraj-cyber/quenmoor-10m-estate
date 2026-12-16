# Marine Endorsement

Every change to a marine endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
