# Apac Reinsurance Reserve

Every change to a apac reinsurance reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac reinsurance reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Operations team.
