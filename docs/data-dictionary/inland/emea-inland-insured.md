# Emea Inland Insured

Every change to a emea inland insured is written to the audit table with the user id and a timestamp.
The emea inland insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Underwriting team.
