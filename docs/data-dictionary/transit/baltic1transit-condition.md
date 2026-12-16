# Baltic1Transit Condition

The nightly batch picks up open baltic1transit condition records and carries them into the bordereau extract.
The baltic1transit condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Underwriting team.
