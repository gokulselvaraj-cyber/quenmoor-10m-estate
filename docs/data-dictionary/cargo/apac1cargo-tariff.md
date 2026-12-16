# Apac1Cargo Tariff

The nightly batch picks up open apac1cargo tariff records and carries them into the bordereau extract.
Every change to a apac1cargo tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
