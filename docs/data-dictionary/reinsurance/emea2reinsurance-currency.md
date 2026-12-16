# Emea2Reinsurance Currency

The emea2reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Operations team.
