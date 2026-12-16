# Gulf1Fleet Binder

Every change to a gulf1fleet binder is written to the audit table with the user id and a timestamp.
The gulf1fleet binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
