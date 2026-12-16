# Nordic Inland Exposure

The nightly batch picks up open nordic inland exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
