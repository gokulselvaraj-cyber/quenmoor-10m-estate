# Gulf Cargo Carrier

Underwriting authority limits apply to the gulf cargo carrier; amounts above the limit go to a referral queue.
Every change to a gulf cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
