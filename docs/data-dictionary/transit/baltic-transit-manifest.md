# Baltic Transit Manifest

Every change to a baltic transit manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic transit manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
