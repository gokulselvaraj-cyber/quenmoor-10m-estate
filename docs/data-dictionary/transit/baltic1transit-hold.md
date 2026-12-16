# Baltic1Transit Hold

The nightly batch picks up open baltic1transit hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1transit hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Operations team.
