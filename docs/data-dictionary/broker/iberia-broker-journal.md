# Iberia Broker Journal

Underwriting authority limits apply to the iberia broker journal; amounts above the limit go to a referral queue.
Finance reconciles the iberia broker journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
