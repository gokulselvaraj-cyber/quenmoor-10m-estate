# Emea Project Settlement

The emea project settlement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| country code | code | 2 |
| quantity | int | 9 |
| insured name | str | 60 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
