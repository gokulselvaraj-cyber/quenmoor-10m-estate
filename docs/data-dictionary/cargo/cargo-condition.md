# Cargo Condition

The nightly batch picks up open cargo condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the cargo condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Underwriting team.
