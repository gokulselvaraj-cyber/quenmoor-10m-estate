# Nordic Liability Accumulation

Every change to a nordic liability accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic liability accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
