# Apac1Marine Slip

Finance reconciles the apac1marine slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1marine slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Underwriting team.
