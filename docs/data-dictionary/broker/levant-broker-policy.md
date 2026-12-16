# Levant Broker Policy

Finance reconciles the levant broker policy totals against the ledger at the end of each period.
Every change to a levant broker policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| cargo class | code | 4 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
