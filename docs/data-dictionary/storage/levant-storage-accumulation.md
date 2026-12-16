# Levant Storage Accumulation

The nightly batch picks up open levant storage accumulation records and carries them into the bordereau extract.
The nightly batch picks up open levant storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Claims team.
