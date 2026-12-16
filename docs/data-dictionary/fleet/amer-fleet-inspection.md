# Amer Fleet Inspection

The nightly batch picks up open amer fleet inspection records and carries them into the bordereau extract.
Every change to a amer fleet inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| created by | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Operations team.
