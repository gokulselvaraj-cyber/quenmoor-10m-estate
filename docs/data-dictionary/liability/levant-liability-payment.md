# Levant Liability Payment

Every change to a levant liability payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant liability payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
