# Apac Offshore Container

Every change to a apac offshore container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| effective date | date | 8 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Operations team.
