# Fleet Instalment

Underwriting authority limits apply to the fleet instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open fleet instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| container count | int | 5 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
