# Iberia Cargo Slip

The nightly batch picks up open iberia cargo slip records and carries them into the bordereau extract.
Every change to a iberia cargo slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Underwriting team.
