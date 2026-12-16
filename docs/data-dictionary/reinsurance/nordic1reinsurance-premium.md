# Nordic1Reinsurance Premium

Every change to a nordic1reinsurance premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1reinsurance premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| status code | code | 3 |

Owner: Reinsurance team.
