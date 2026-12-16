# Gulf Marine Instalment

Underwriting authority limits apply to the gulf marine instalment; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf marine instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
