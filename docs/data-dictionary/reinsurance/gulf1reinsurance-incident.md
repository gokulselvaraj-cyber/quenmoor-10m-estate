# Gulf1Reinsurance Incident

The gulf1reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1reinsurance incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
