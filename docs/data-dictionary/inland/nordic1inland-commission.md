# Nordic1Inland Commission

Underwriting authority limits apply to the nordic1inland commission; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
