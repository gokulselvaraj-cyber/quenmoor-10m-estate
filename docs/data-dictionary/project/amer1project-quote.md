# Amer1Project Quote

Underwriting authority limits apply to the amer1project quote; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1project quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| container count | int | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.
