# Apac Inland Manifest

Finance reconciles the apac inland manifest totals against the ledger at the end of each period.
Every change to a apac inland manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |

Owner: Claims team.
