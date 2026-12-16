# Amer1Broker Retrocession

Every change to a amer1broker retrocession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1broker retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Underwriting team.
