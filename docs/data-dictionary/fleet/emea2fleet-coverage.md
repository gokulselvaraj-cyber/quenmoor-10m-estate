# Emea2Fleet Coverage

The emea2fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2fleet coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Reinsurance team.
