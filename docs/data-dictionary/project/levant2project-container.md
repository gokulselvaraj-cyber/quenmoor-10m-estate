# Levant2Project Container

The levant2project container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2project container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
