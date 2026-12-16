# Amer Reinsurance Quote

Every change to a amer reinsurance quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer reinsurance quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Reinsurance team.
