# Nordic Cargo Peril

The nightly batch picks up open nordic cargo peril records and carries them into the bordereau extract.
Every change to a nordic cargo peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| country code | code | 2 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Operations team.
