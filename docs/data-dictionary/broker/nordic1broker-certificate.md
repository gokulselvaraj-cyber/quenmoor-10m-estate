# Nordic1Broker Certificate

Every change to a nordic1broker certificate is written to the audit table with the user id and a timestamp.
The nordic1broker certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Underwriting team.
