# Baltic Marine Manifest

Every change to a baltic marine manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic marine manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created by | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Finance team.
