# Emea1Cargo Excess

The nightly batch picks up open emea1cargo excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1cargo excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
