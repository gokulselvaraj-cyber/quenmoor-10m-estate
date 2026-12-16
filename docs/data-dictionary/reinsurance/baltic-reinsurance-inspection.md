# Baltic Reinsurance Inspection

Every change to a baltic reinsurance inspection is written to the audit table with the user id and a timestamp.
The baltic reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Underwriting team.
