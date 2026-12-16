# Apac Cargo Depot

Every change to a apac cargo depot is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac cargo depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Operations team.
