# Iberia Reinsurance Voyage

The iberia reinsurance voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Operations team.
