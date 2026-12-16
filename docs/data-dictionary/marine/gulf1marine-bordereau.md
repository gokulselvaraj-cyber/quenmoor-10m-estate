# Gulf1Marine Bordereau

The nightly batch picks up open gulf1marine bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1marine bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Operations team.
