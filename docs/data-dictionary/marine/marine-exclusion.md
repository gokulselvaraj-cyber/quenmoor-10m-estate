# Marine Exclusion

Every change to a marine exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open marine exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| created by | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Underwriting team.
