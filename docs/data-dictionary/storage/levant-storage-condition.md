# Levant Storage Condition

The levant storage condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant storage condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
