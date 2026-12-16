# Levant2Reinsurance Instalment

The levant2reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2reinsurance instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| country code | code | 2 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Operations team.
