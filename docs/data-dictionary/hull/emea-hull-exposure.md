# Emea Hull Exposure

Every change to a emea hull exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea hull exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
