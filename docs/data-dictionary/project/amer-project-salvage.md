# Amer Project Salvage

Every change to a amer project salvage is written to the audit table with the user id and a timestamp.
The amer project salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
