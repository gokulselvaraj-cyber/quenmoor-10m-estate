# Emea Reinsurance Journal

Every change to a emea reinsurance journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea reinsurance journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| quantity | int | 9 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| created ts | ts | 26 |

Owner: Operations team.
