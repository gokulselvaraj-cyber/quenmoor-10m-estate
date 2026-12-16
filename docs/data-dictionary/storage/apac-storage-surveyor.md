# Apac Storage Surveyor

The apac storage surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac storage surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
