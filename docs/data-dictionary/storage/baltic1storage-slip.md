# Baltic1Storage Slip

Finance reconciles the baltic1storage slip totals against the ledger at the end of each period.
Every change to a baltic1storage slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Underwriting team.
