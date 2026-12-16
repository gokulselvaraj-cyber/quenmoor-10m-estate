# Amer1Liability Voyage

Every change to a amer1liability voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1liability voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
