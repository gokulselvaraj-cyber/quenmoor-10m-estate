# Baltic Broker Clause

Every change to a baltic broker clause is written to the audit table with the user id and a timestamp.
Every change to a baltic broker clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
