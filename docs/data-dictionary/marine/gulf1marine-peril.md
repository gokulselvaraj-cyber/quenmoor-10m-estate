# Gulf1Marine Peril

Every change to a gulf1marine peril is written to the audit table with the user id and a timestamp.
The gulf1marine peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| insured name | str | 60 |
| container count | int | 5 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
