# Cargo Claim

The nightly batch picks up open cargo claim records and carries them into the bordereau extract.
The cargo claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| peril code | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Claims team.
