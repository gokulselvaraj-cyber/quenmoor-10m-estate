# Emea Fleet Exclusion

Every change to a emea fleet exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea fleet exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| contact email | str | 80 |
| status code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
