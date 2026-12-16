# Baltic1Transit Adjuster

The baltic1transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1transit adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
