# Baltic1Liability Policy

The baltic1liability policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1liability policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| container count | int | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Claims team.
