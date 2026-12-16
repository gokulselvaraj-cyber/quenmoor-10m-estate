# Hull Voyage

Finance reconciles the hull voyage totals against the ledger at the end of each period.
Every change to a hull voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Operations team.
