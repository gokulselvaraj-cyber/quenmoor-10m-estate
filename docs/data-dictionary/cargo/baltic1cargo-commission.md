# Baltic1Cargo Commission

Underwriting authority limits apply to the baltic1cargo commission; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1cargo commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
