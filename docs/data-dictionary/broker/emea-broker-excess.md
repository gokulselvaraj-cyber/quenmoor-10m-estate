# Emea Broker Excess

Every change to a emea broker excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea broker excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| created by | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Operations team.
