# Gulf1Reinsurance Slip

Underwriting authority limits apply to the gulf1reinsurance slip; amounts above the limit go to a referral queue.
The gulf1reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
