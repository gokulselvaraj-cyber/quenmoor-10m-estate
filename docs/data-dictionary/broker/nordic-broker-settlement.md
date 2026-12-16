# Nordic Broker Settlement

Underwriting authority limits apply to the nordic broker settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic broker settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
