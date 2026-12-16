# Baltic1Transit Surveyor

Finance reconciles the baltic1transit surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1transit surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| peril code | code | 4 |

Owner: Operations team.
