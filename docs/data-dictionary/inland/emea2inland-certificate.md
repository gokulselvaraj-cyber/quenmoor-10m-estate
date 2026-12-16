# Emea2Inland Certificate

Every change to a emea2inland certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2inland certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| cargo class | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| created by | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
