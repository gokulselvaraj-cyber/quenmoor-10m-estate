# Storage Limit

The nightly batch picks up open storage limit records and carries them into the bordereau extract.
The nightly batch picks up open storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
