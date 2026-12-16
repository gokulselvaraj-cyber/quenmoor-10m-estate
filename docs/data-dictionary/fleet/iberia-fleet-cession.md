# Iberia Fleet Cession

Underwriting authority limits apply to the iberia fleet cession; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia fleet cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| country code | code | 2 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
