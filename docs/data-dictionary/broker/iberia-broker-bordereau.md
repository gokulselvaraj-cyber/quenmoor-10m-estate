# Iberia Broker Bordereau

Underwriting authority limits apply to the iberia broker bordereau; amounts above the limit go to a referral queue.
Finance reconciles the iberia broker bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Claims team.
