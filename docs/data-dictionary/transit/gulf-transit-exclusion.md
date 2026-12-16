# Gulf Transit Exclusion

Finance reconciles the gulf transit exclusion totals against the ledger at the end of each period.
Every change to a gulf transit exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Claims team.
