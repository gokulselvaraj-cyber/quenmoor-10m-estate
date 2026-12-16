# Baltic1Marine Commission

The nightly batch picks up open baltic1marine commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1marine commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Claims team.
