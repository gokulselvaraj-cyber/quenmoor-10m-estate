# Marine Allocation

Every change to a marine allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the marine allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 16 |
| status code | code | 3 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Underwriting team.
