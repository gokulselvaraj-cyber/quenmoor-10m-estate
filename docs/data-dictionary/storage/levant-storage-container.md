# Levant Storage Container

Every change to a levant storage container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant storage container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| container count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Operations team.
