# Iberia1Transit Bordereau

The nightly batch picks up open iberia1transit bordereau records and carries them into the bordereau extract.
The iberia1transit bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
