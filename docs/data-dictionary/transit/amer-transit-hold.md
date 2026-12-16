# Amer Transit Hold

Every change to a amer transit hold is written to the audit table with the user id and a timestamp.
The amer transit hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
