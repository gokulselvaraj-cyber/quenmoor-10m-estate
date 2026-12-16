# Transit Manifest

Every change to a transit manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open transit manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
