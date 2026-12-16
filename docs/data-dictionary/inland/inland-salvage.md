# Inland Salvage

Underwriting authority limits apply to the inland salvage; amounts above the limit go to a referral queue.
Every change to a inland salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
