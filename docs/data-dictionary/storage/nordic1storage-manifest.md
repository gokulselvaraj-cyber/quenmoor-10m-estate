# Nordic1Storage Manifest

The nordic1storage manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1storage manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
