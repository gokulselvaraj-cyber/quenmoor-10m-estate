# Reinsurance Payment

Every change to a reinsurance payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the reinsurance payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Reinsurance team.
