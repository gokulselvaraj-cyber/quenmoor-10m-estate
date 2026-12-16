# Nordic1Transit Excess

Finance reconciles the nordic1transit excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1transit excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
