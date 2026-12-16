# Baltic1Broker Binder

Underwriting authority limits apply to the baltic1broker binder; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
