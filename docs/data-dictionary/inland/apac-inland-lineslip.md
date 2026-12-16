# Apac Inland Lineslip

Every change to a apac inland lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the apac inland lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
