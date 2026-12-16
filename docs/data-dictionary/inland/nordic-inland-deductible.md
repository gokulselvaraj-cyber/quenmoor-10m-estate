# Nordic Inland Deductible

The nightly batch picks up open nordic inland deductible records and carries them into the bordereau extract.
Every change to a nordic inland deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Finance team.
