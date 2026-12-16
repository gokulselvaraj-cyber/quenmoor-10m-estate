# Iberia1Hull Exclusion

The nightly batch picks up open iberia1hull exclusion records and carries them into the bordereau extract.
Every change to a iberia1hull exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| container count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
