# Baltic Transit Carrier

Underwriting authority limits apply to the baltic transit carrier; amounts above the limit go to a referral queue.
Every change to a baltic transit carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
