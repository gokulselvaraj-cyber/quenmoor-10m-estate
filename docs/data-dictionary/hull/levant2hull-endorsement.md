# Levant2Hull Endorsement

The nightly batch picks up open levant2hull endorsement records and carries them into the bordereau extract.
The levant2hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| created by | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| insured name | str | 60 |

Owner: Operations team.
