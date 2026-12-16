# Emea1Storage Manifest

Every change to a emea1storage manifest is written to the audit table with the user id and a timestamp.
The emea1storage manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Reinsurance team.
