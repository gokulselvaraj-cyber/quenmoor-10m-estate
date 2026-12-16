# Nordic1Reinsurance Referral

Every change to a nordic1reinsurance referral is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1reinsurance referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |
| status code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Operations team.
