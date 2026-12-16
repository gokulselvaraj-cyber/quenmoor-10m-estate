# Emea2Offshore Accumulation

Underwriting authority limits apply to the emea2offshore accumulation; amounts above the limit go to a referral queue.
Finance reconciles the emea2offshore accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Operations team.
