# Levant2Cargo Coverage

Every change to a levant2cargo coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2cargo coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Operations team.
