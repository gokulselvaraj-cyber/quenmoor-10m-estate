# Emea2Fleet Depot

The emea2fleet depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2fleet depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| insured name | str | 60 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Operations team.
