# Emea2Fleet Treaty

The emea2fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2fleet treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Claims team.
