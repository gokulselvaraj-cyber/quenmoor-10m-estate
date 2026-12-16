# Emea1Transit Premium

Every change to a emea1transit premium is written to the audit table with the user id and a timestamp.
The emea1transit premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| country code | code | 2 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |

Owner: Claims team.
