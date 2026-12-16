# Apac1Project Inspection

Every change to a apac1project inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1project inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Operations team.
