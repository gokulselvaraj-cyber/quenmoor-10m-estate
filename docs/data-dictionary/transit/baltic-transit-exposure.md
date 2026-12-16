# Baltic Transit Exposure

Underwriting authority limits apply to the baltic transit exposure; amounts above the limit go to a referral queue.
Every change to a baltic transit exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| remarks | str | 120 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |

Owner: Claims team.
