# Apac Cargo Deductible

Every change to a apac cargo deductible is written to the audit table with the user id and a timestamp.
Every change to a apac cargo deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Reinsurance team.
