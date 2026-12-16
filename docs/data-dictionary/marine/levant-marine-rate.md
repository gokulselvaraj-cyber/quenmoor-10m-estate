# Levant Marine Rate

The levant marine rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant marine rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
