# Emea2Project Route

The nightly batch picks up open emea2project route records and carries them into the bordereau extract.
The emea2project route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| country code | code | 2 |
| broker ref | str | 14 |
| container count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Reinsurance team.
