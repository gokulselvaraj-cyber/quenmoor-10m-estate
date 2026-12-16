# Apac Liability Hold

The apac liability hold is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Reinsurance team.
