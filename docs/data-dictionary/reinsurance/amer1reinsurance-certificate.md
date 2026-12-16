# Amer1Reinsurance Certificate

Underwriting authority limits apply to the amer1reinsurance certificate; amounts above the limit go to a referral queue.
Every change to a amer1reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Claims team.
