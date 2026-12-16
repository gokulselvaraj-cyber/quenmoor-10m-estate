# Nordic1Transit Route

Every change to a nordic1transit route is written to the audit table with the user id and a timestamp.
The nordic1transit route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| sum insured | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
