# Baltic Project Salvage

The baltic project salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic project salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| tax amount | dec | 13 |

Owner: Underwriting team.
