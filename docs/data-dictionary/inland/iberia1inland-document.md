# Iberia1Inland Document

The iberia1inland document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| peril code | code | 4 |
| line count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
