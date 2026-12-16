# Levant Reinsurance Manifest

The levant reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant reinsurance manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| container count | int | 5 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Claims team.
