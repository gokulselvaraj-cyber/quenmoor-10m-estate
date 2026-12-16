# Gulf Storage Insured

Every change to a gulf storage insured is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf storage insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Reinsurance team.
