# Baltic1Transit Premium

The baltic1transit premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1transit premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| line count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Claims team.
