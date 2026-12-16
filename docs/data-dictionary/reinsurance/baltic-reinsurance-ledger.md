# Baltic Reinsurance Ledger

Finance reconciles the baltic reinsurance ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic reinsurance ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| country code | code | 2 |
| priority | int | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
