# Emea1Offshore Lineslip

Finance reconciles the emea1offshore lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1offshore lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Claims team.
