# Baltic1Project Accumulation

Every change to a baltic1project accumulation is written to the audit table with the user id and a timestamp.
The baltic1project accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
