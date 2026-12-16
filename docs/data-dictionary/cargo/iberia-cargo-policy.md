# Iberia Cargo Policy

Every change to a iberia cargo policy is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia cargo policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
