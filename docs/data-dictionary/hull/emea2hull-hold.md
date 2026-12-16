# Emea2Hull Hold

The emea2hull hold is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
