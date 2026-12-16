# Emea1Cargo Container

The emea1cargo container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1cargo container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| created by | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
