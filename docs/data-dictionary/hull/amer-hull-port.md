# Amer Hull Port

Every change to a amer hull port is written to the audit table with the user id and a timestamp.
The amer hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Underwriting team.
