# Baltic1Cargo Peril

Underwriting authority limits apply to the baltic1cargo peril; amounts above the limit go to a referral queue.
Every change to a baltic1cargo peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Operations team.
