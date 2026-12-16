# Nordic1Reinsurance Claim

Every change to a nordic1reinsurance claim is written to the audit table with the user id and a timestamp.
Every change to a nordic1reinsurance claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Operations team.
