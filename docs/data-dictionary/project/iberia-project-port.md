# Iberia Project Port

The nightly batch picks up open iberia project port records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia project port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Underwriting team.
