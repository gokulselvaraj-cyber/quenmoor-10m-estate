# Emea2Project Claim

The emea2project claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2project claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Operations team.
