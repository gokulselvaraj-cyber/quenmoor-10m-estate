# Apac1Cargo Settlement

Every change to a apac1cargo settlement is written to the audit table with the user id and a timestamp.
Every change to a apac1cargo settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
