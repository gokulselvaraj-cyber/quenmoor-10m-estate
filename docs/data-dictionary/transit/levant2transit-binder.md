# Levant2Transit Binder

The levant2transit binder is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| peril code | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Operations team.
