# Amer Cargo Route

The nightly batch picks up open amer cargo route records and carries them into the bordereau extract.
Every change to a amer cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| line count | int | 5 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
