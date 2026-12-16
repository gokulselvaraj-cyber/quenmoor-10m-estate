# Emea Hull Statement

The emea hull statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Claims team.
