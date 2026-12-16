# Apac1Hull Rate

Every change to a apac1hull rate is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1hull rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| quantity | int | 9 |
| net amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Operations team.
