# Nordic Cargo Salvage

The nightly batch picks up open nordic cargo salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic cargo salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| container count | int | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
