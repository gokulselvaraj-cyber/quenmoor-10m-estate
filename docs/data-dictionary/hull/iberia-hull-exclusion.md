# Iberia Hull Exclusion

The nightly batch picks up open iberia hull exclusion records and carries them into the bordereau extract.
Every change to a iberia hull exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
