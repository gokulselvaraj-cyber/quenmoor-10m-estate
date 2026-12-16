# Apac Fleet Container

Every change to a apac fleet container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac fleet container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Claims team.
