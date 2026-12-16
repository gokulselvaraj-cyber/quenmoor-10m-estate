# Amer Hull Treaty

Every change to a amer hull treaty is written to the audit table with the user id and a timestamp.
The amer hull treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| country code | code | 2 |
| status code | code | 3 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| effective date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Claims team.
