# Levant2Inland Journal

The levant2inland journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
