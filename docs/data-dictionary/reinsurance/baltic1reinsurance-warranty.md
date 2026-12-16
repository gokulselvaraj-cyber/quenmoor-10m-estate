# Baltic1Reinsurance Warranty

Every change to a baltic1reinsurance warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1reinsurance warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| country code | code | 2 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Reinsurance team.
