# Levant Marine Slip

Every change to a levant marine slip is written to the audit table with the user id and a timestamp.
The levant marine slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
