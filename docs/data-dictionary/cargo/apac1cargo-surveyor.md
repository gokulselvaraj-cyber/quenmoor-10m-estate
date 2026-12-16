# Apac1Cargo Surveyor

The nightly batch picks up open apac1cargo surveyor records and carries them into the bordereau extract.
The apac1cargo surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 16 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Underwriting team.
