# Baltic Marine Exposure

Finance reconciles the baltic marine exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic marine exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Claims team.
