# Emea2Storage Invoice

The nightly batch picks up open emea2storage invoice records and carries them into the bordereau extract.
Every change to a emea2storage invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Underwriting team.
