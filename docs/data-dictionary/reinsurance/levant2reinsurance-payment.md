# Levant2Reinsurance Payment

Every change to a levant2reinsurance payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2reinsurance payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
