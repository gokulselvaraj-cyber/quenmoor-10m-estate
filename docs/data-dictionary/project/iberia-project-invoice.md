# Iberia Project Invoice

The iberia project invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia project invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Underwriting team.
