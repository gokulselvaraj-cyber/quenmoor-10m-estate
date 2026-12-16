# Baltic Liability Document

Finance reconciles the baltic liability document totals against the ledger at the end of each period.
Every change to a baltic liability document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Reinsurance team.
