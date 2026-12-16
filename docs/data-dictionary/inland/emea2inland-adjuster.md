# Emea2Inland Adjuster

The emea2inland adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| status code | code | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
