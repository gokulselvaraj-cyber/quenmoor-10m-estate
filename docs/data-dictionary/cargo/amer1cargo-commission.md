# Amer1Cargo Commission

Underwriting authority limits apply to the amer1cargo commission; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1cargo commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| insured name | str | 60 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Operations team.
