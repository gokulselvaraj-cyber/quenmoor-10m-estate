# Levant Storage Journal

The nightly batch picks up open levant storage journal records and carries them into the bordereau extract.
Every change to a levant storage journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 10 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Finance team.
