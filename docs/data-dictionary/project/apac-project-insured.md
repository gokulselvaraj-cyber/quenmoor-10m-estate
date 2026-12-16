# Apac Project Insured

The apac project insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac project insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Reinsurance team.
