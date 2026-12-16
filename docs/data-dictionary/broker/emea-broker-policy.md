# Emea Broker Policy

The nightly batch picks up open emea broker policy records and carries them into the bordereau extract.
The nightly batch picks up open emea broker policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Finance team.
