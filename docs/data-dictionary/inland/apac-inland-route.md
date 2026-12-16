# Apac Inland Route

Every change to a apac inland route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac inland route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Underwriting team.
