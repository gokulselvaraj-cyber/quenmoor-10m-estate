# Levant Broker Coverage

The levant broker coverage is created when the broker binds cover and is closed once the final settlement is posted.
The levant broker coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Underwriting team.
