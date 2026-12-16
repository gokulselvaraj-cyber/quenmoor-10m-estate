# Emea1Transit Policy

The emea1transit policy is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1transit policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Underwriting team.
