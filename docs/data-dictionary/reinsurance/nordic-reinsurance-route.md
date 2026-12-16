# Nordic Reinsurance Route

The nightly batch picks up open nordic reinsurance route records and carries them into the bordereau extract.
The nightly batch picks up open nordic reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Operations team.
