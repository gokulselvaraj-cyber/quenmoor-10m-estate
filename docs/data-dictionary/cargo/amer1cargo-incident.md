# Amer1Cargo Incident

Underwriting authority limits apply to the amer1cargo incident; amounts above the limit go to a referral queue.
Every change to a amer1cargo incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |

Owner: Finance team.
