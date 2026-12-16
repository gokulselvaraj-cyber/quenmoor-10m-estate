# Nordic1Fleet Inspection

The nightly batch picks up open nordic1fleet inspection records and carries them into the bordereau extract.
The nordic1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Underwriting team.
