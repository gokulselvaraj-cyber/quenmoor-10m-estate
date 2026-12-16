# Nordic1Offshore Carrier

The nightly batch picks up open nordic1offshore carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1offshore carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| country code | code | 2 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Operations team.
