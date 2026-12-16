# Baltic Marine Statement

The nightly batch picks up open baltic marine statement records and carries them into the bordereau extract.
The baltic marine statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Claims team.
