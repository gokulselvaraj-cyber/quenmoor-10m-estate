# Levant Inland Rate

The levant inland rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant inland rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
