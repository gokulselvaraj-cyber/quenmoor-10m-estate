# Amer Fleet Settlement

Every change to a amer fleet settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer fleet settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| priority | int | 3 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Finance team.
