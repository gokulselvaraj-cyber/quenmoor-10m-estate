# Gulf1Project Exposure

Every change to a gulf1project exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1project exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
