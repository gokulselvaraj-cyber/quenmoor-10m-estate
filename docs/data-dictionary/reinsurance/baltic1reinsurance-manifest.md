# Baltic1Reinsurance Manifest

Underwriting authority limits apply to the baltic1reinsurance manifest; amounts above the limit go to a referral queue.
The baltic1reinsurance manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Underwriting team.
