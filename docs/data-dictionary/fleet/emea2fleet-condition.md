# Emea2Fleet Condition

The emea2fleet condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2fleet condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
