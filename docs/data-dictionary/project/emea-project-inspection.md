# Emea Project Inspection

The emea project inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea project inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
