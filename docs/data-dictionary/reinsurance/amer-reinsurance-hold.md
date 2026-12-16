# Amer Reinsurance Hold

The amer reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer reinsurance hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Claims team.
