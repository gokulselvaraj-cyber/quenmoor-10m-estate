# Emea Cargo Invoice

The nightly batch picks up open emea cargo invoice records and carries them into the bordereau extract.
Every change to a emea cargo invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| line count | int | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Operations team.
