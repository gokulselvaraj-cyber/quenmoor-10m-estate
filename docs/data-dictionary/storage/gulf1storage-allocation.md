# Gulf1Storage Allocation

Underwriting authority limits apply to the gulf1storage allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1storage allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| currency code | code | 3 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Underwriting team.
