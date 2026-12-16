# Emea Storage Peril

Every change to a emea storage peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.
