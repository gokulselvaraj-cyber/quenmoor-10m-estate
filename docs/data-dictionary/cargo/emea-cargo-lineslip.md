# Emea Cargo Lineslip

The nightly batch picks up open emea cargo lineslip records and carries them into the bordereau extract.
Every change to a emea cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
