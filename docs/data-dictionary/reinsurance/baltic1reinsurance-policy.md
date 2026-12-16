# Baltic1Reinsurance Policy

The baltic1reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1reinsurance policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
