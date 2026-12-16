# Levant Hull Condition

Every change to a levant hull condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant hull condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
