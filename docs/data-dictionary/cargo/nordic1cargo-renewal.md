# Nordic1Cargo Renewal

Underwriting authority limits apply to the nordic1cargo renewal; amounts above the limit go to a referral queue.
Every change to a nordic1cargo renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
