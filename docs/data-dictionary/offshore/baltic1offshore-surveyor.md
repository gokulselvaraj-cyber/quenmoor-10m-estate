# Baltic1Offshore Surveyor

The nightly batch picks up open baltic1offshore surveyor records and carries them into the bordereau extract.
The baltic1offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| container count | int | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Claims team.
