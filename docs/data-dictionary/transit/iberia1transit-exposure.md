# Iberia1Transit Exposure

Finance reconciles the iberia1transit exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1transit exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| created by | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Claims team.
