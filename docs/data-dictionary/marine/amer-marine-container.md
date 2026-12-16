# Amer Marine Container

Every change to a amer marine container is written to the audit table with the user id and a timestamp.
The amer marine container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| created by | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Reinsurance team.
