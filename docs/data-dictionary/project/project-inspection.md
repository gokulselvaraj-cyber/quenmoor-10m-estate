# Project Inspection

The project inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a project inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Underwriting team.
