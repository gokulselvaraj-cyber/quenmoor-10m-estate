# Emea2Hull Policy

The nightly batch picks up open emea2hull policy records and carries them into the bordereau extract.
The emea2hull policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Operations team.
