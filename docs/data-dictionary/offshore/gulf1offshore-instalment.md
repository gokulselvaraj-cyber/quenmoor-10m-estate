# Gulf1Offshore Instalment

The nightly batch picks up open gulf1offshore instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1offshore instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| created by | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
