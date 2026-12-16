# Transit Binder

Underwriting authority limits apply to the transit binder; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Finance team.
