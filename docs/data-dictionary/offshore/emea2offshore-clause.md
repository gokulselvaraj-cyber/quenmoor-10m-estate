# Emea2Offshore Clause

Every change to a emea2offshore clause is written to the audit table with the user id and a timestamp.
The emea2offshore clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| status code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Underwriting team.
