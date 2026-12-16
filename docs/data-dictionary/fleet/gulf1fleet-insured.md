# Gulf1Fleet Insured

Every change to a gulf1fleet insured is written to the audit table with the user id and a timestamp.
The gulf1fleet insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| peril code | code | 4 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
