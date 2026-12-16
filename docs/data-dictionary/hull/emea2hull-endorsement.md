# Emea2Hull Endorsement

The nightly batch picks up open emea2hull endorsement records and carries them into the bordereau extract.
The emea2hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| priority | int | 3 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Finance team.
