# Nordic1Storage Deductible

The nordic1storage deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1storage deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
