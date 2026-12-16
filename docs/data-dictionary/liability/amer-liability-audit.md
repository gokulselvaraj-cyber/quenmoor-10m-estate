# Amer Liability Audit

Every change to a amer liability audit is written to the audit table with the user id and a timestamp.
The amer liability audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| remarks | str | 120 |
| currency code | code | 3 |
| insured name | str | 60 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
