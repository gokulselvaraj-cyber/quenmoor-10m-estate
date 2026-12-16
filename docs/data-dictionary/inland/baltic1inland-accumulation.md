# Baltic1Inland Accumulation

Underwriting authority limits apply to the baltic1inland accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1inland accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| created ts | ts | 26 |

Owner: Finance team.
