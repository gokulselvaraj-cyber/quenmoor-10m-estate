# Iberia Hull Statement

The nightly batch picks up open iberia hull statement records and carries them into the bordereau extract.
The iberia hull statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
