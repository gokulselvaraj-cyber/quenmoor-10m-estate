# Gulf Offshore Deductible

Every change to a gulf offshore deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
