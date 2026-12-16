# Baltic Storage Claim

Underwriting authority limits apply to the baltic storage claim; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic storage claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
