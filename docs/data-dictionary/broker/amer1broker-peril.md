# Amer1Broker Peril

Underwriting authority limits apply to the amer1broker peril; amounts above the limit go to a referral queue.
Finance reconciles the amer1broker peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| priority | int | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
