# Emea2Fleet Deductible

The emea2fleet deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2fleet deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
