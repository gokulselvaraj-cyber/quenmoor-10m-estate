# Gulf1Inland Ledger

Every change to a gulf1inland ledger is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Operations team.
