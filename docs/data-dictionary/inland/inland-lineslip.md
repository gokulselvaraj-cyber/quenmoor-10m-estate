# Inland Lineslip

Underwriting authority limits apply to the inland lineslip; amounts above the limit go to a referral queue.
Finance reconciles the inland lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Claims team.
