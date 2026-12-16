# Baltic1Reinsurance Excess

Every change to a baltic1reinsurance excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Reinsurance team.
