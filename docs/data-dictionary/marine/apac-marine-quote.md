# Apac Marine Quote

Every change to a apac marine quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac marine quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
