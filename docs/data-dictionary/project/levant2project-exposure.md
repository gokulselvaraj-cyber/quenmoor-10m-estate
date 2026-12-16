# Levant2Project Exposure

Every change to a levant2project exposure is written to the audit table with the user id and a timestamp.
The levant2project exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
