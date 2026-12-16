# Apac Storage Commission

Every change to a apac storage commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac storage commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| country code | code | 2 |
| priority | int | 3 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
