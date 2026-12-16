# Apac Fleet Excess

The nightly batch picks up open apac fleet excess records and carries them into the bordereau extract.
The apac fleet excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| country code | code | 2 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
