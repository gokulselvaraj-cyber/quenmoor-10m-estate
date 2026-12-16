# Baltic Offshore Exclusion

Finance reconciles the baltic offshore exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic offshore exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Reinsurance team.
