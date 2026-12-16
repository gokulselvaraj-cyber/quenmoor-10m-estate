# Amer Reinsurance Port

The amer reinsurance port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| contact email | str | 80 |
| net amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
