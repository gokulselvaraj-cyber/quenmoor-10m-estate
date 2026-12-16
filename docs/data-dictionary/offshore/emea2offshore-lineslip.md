# Emea2Offshore Lineslip

Underwriting authority limits apply to the emea2offshore lineslip; amounts above the limit go to a referral queue.
Finance reconciles the emea2offshore lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| container count | int | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Underwriting team.
