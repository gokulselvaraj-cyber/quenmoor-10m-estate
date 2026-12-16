# Reinsurance Instalment

Every change to a reinsurance instalment is written to the audit table with the user id and a timestamp.
The reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Claims team.
