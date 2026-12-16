# Gulf Marine Coverage

The gulf marine coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf marine coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 10 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| line count | int | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Claims team.
