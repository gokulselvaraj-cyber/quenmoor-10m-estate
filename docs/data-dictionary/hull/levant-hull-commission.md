# Levant Hull Commission

Every change to a levant hull commission is written to the audit table with the user id and a timestamp.
Finance reconciles the levant hull commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Underwriting team.
