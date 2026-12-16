# Emea2Marine Exposure

Every change to a emea2marine exposure is written to the audit table with the user id and a timestamp.
The emea2marine exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| remarks | str | 120 |
| container count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |

Owner: Reinsurance team.
