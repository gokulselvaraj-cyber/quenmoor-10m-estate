# Levant2Marine Carrier

Finance reconciles the levant2marine carrier totals against the ledger at the end of each period.
Every change to a levant2marine carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
