# Amer1Reinsurance Exclusion

Every change to a amer1reinsurance exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1reinsurance exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Operations team.
