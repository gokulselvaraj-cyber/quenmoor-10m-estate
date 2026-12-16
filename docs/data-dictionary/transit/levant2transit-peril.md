# Levant2Transit Peril

Every change to a levant2transit peril is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2transit peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| remarks | str | 120 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Claims team.
