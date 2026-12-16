# Emea1Project Settlement

The nightly batch picks up open emea1project settlement records and carries them into the bordereau extract.
Every change to a emea1project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| priority | int | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
