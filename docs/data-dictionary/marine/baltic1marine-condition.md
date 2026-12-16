# Baltic1Marine Condition

Underwriting authority limits apply to the baltic1marine condition; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |
| peril code | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
