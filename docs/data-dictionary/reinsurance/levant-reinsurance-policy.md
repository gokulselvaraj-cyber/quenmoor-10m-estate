# Levant Reinsurance Policy

The nightly batch picks up open levant reinsurance policy records and carries them into the bordereau extract.
The nightly batch picks up open levant reinsurance policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
