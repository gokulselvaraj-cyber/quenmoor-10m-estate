# Iberia1Reinsurance Quote

The iberia1reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1reinsurance quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
