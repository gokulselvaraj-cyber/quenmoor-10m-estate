# Gulf1Fleet Carrier

Every change to a gulf1fleet carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1fleet carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
