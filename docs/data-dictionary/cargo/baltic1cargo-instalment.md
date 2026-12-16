# Baltic1Cargo Instalment

Every change to a baltic1cargo instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1cargo instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |

Owner: Operations team.
