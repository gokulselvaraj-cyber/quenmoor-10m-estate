# Levant2Liability Payment

Finance reconciles the levant2liability payment totals against the ledger at the end of each period.
Every change to a levant2liability payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| remarks | str | 120 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
