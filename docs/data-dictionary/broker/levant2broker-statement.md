# Levant2Broker Statement

The nightly batch picks up open levant2broker statement records and carries them into the bordereau extract.
Every change to a levant2broker statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| voyage ref | str | 16 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Operations team.
