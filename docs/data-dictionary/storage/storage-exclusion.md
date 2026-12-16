# Storage Exclusion

Every change to a storage exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open storage exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Operations team.
