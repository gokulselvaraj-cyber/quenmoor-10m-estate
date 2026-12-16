# Apac Offshore Accumulation

Finance reconciles the apac offshore accumulation totals against the ledger at the end of each period.
Every change to a apac offshore accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
