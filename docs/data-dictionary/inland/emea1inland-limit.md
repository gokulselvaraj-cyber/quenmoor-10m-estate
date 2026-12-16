# Emea1Inland Limit

Every change to a emea1inland limit is written to the audit table with the user id and a timestamp.
Every change to a emea1inland limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| currency code | code | 3 |
| insured name | str | 60 |
| status code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
