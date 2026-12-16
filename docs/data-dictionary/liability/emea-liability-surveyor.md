# Emea Liability Surveyor

The nightly batch picks up open emea liability surveyor records and carries them into the bordereau extract.
Every change to a emea liability surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Underwriting team.
