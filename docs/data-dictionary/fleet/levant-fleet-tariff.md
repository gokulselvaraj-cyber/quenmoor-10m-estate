# Levant Fleet Tariff

Every change to a levant fleet tariff is written to the audit table with the user id and a timestamp.
Every change to a levant fleet tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| tax amount | dec | 13 |
| status code | code | 3 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Underwriting team.
