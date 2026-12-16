# Emea Cargo Endorsement

Every change to a emea cargo endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
