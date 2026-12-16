# Gulf Hull Bordereau

Underwriting authority limits apply to the gulf hull bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf hull bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| created by | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
