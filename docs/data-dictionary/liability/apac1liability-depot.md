# Apac1Liability Depot

The nightly batch picks up open apac1liability depot records and carries them into the bordereau extract.
Every change to a apac1liability depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
