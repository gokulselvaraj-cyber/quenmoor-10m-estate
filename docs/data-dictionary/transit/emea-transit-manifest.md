# Emea Transit Manifest

Finance reconciles the emea transit manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea transit manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| peril code | code | 4 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Reinsurance team.
