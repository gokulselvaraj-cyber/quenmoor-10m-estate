# Amer1Reinsurance Accumulation

Every change to a amer1reinsurance accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1reinsurance accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Claims team.
