# Apac Transit Accumulation

Every change to a apac transit accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the apac transit accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
