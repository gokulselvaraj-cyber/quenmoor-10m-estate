# Apac1Inland Policy

The apac1inland policy is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1inland policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| created by | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.
