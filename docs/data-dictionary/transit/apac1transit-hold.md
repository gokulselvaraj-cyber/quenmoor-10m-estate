# Apac1Transit Hold

The apac1transit hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1transit hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Operations team.
