# Gulf1Cargo Carrier

Every change to a gulf1cargo carrier is written to the audit table with the user id and a timestamp.
The gulf1cargo carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
