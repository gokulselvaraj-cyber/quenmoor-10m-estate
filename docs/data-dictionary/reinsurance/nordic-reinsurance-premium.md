# Nordic Reinsurance Premium

The nightly batch picks up open nordic reinsurance premium records and carries them into the bordereau extract.
Every change to a nordic reinsurance premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Underwriting team.
