# Apac Project Lineslip

The nightly batch picks up open apac project lineslip records and carries them into the bordereau extract.
Every change to a apac project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Claims team.
