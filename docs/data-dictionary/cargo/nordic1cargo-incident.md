# Nordic1Cargo Incident

The nordic1cargo incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Underwriting team.
