# Nordic Project Journal

The nightly batch picks up open nordic project journal records and carries them into the bordereau extract.
Every change to a nordic project journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Operations team.
