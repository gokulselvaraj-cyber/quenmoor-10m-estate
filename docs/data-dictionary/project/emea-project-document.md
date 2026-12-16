# Emea Project Document

The emea project document is created when the broker binds cover and is closed once the final settlement is posted.
The emea project document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Claims team.
